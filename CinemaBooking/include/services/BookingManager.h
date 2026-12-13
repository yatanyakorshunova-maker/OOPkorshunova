
#pragma once

#include "models/Booking.h"
#include "models/Session.h"
#include "services/Database.h"

#include <map>
#include <memory>

class BookingManager {
private:
    std::map<int, std::shared_ptr<Session>> sessions_;
    std::map<int, Booking> bookings_;

    int nextBookingId_ = 1;
    int nextTicketId_ = 1;

    Database database_;

public:
    BookingManager();

    void addSession(std::shared_ptr<Session> session);

    const std::map<int, std::shared_ptr<Session>>& getSessions() const;
    const std::map<int, Booking>& getBookings() const;

    int createBooking(int sessionId, int row, int seatNumber);
    void cancelBooking(int bookingId);

    void restoreBookings();
};
