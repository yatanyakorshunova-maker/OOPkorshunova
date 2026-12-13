
#include "services/BookingManager.h"

#include <algorithm>
#include <stdexcept>
#include <map>
#include <utility>

BookingManager::BookingManager() = default;

void BookingManager::addSession(std::shared_ptr<Session> session) {
    if (!session) {
        throw std::invalid_argument("Session cannot be null");
    }

    if (sessions_.count(session->getId())) {
        throw std::invalid_argument("Session already exists");
    }

    sessions_.emplace(session->getId(), std::move(session));
}

const std::map<int, std::shared_ptr<Session>>&
BookingManager::getSessions() const {
    return sessions_;
}

const std::map<int, Booking>& BookingManager::getBookings() const {
    return bookings_;
}

int BookingManager::createBooking(int sessionId, int row, int seatNumber) {
    auto it = sessions_.find(sessionId);

    if (it == sessions_.end()) {
        throw std::invalid_argument("Session not found");
    }

    Session& session = *it->second;

    if (!session.isSeatAvailable(row, seatNumber)) {
        throw std::runtime_error("Seat is unavailable");
    }

    const Seat* seat = session.getHall().findSeat(row, seatNumber);

    if (!seat) {
        throw std::invalid_argument("Seat not found");
    }

    const double price = seat->getPrice(session.getBasePrice());

    const int bookingId = nextBookingId_;
    const int ticketId = nextTicketId_;

    Booking booking(bookingId);

    booking.addTicket(
        Ticket(ticketId, sessionId, row, seatNumber, price)
    );

    // Сначала сохраняем бронирование в SQLite.
    database_.saveBooking(booking);

    // Затем обновляем состояние программы.
    session.occupySeat(row, seatNumber);

    bookings_.emplace(bookingId, std::move(booking));

    ++nextBookingId_;
    ++nextTicketId_;

    return bookingId;
}

void BookingManager::cancelBooking(int bookingId) {
    auto bookingIt = bookings_.find(bookingId);

    if (bookingIt == bookings_.end()) {
        throw std::invalid_argument("Booking not found");
    }

    if (!bookingIt->second.isActive()) {
        throw std::runtime_error("Booking is already cancelled");
    }

    // Сначала сохраняем отмену в SQLite.
    database_.cancelBooking(bookingId);

    // Освобождаем места.
    for (const Ticket& ticket : bookingIt->second.getTickets()) {
        auto sessionIt = sessions_.find(ticket.getSessionId());

        if (sessionIt != sessions_.end()) {
            sessionIt->second->releaseSeat(
                ticket.getRow(),
                ticket.getSeatNumber()
            );
        }
    }

    bookingIt->second.cancel();
}

void BookingManager::restoreBookings() {
    const std::vector<StoredTicket> storedTickets =
        database_.loadTickets();

    std::map<int, bool> bookingStatuses;

    for (const StoredTicket& stored : storedTickets) {
        // Находим сеанс.
        auto sessionIt = sessions_.find(stored.sessionId);

        // Создаём бронирование, если его ещё нет.
        auto bookingIt = bookings_.find(stored.bookingId);

        if (bookingIt == bookings_.end()) {
            bookingIt = bookings_.emplace(
                stored.bookingId,
                Booking(stored.bookingId)
            ).first;
        }

        // Восстанавливаем билет.
        bookingIt->second.addTicket(
            Ticket(
                stored.ticketId,
                stored.sessionId,
                stored.row,
                stored.seatNumber,
                stored.price
            )
        );

        bookingStatuses[stored.bookingId] = stored.active;

        // Занимаем место только для активного бронирования.
        if (stored.active && sessionIt != sessions_.end()) {
            if (sessionIt->second->isSeatAvailable(
                    stored.row,
                    stored.seatNumber
                )) {
                sessionIt->second->occupySeat(
                    stored.row,
                    stored.seatNumber
                );
            } else {
                throw std::runtime_error(
                    "Cannot restore booking: seat is already occupied"
                );
            }
        }

        // Обновляем счётчики ID, чтобы не создавать дубликаты.
        nextBookingId_ = std::max(
            nextBookingId_,
            stored.bookingId + 1
        );

        nextTicketId_ = std::max(
            nextTicketId_,
            stored.ticketId + 1
        );
    }

    // Отменяем бронирования только после восстановления всех билетов.
    for (const auto& status : bookingStatuses) {
        if (!status.second) {
            bookings_.at(status.first).cancel();
        }
    }
}
