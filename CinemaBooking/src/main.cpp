
#include "models/Movie.h"
#include "models/Hall.h"
#include "models/StandardSeat.h"
#include "models/VipSeat.h"
#include "models/Session.h"
#include "services/BookingManager.h"

#include "httplib.h"
#include "nlohmann/json.hpp"

#include <iostream>
#include <memory>
#include <mutex>
#include <string>

using json = nlohmann::json;

// Отправка JSON-ответа
void sendJson(httplib::Response& res, const json& data, int status = 200) {
    res.status = status;
    res.set_content(data.dump(4), "application/json; charset=utf-8");
}

// Создание JSON одного сеанса
json sessionToJson(const Session& session) {
    return {
        {"id", session.getId()},
        {"movie", session.getMovie().getTitle()},
        {"genre", session.getMovie().getGenre()},
        {"duration", session.getMovie().getDurationMinutes()},
        {"hall", session.getHall().getName()},
        {"date_time", session.getDateTime()},
        {"base_price", session.getBasePrice()}
    };
}

// Создание JSON всех мест зала
json seatsToJson(const Session& session) {
    json result = json::array();

    for (const auto& seat : session.getHall().getSeats()) {
        result.push_back({
            {"row", seat->getRow()},
            {"number", seat->getNumber()},
            {"type", seat->getType()},
            {"price", seat->getPrice(session.getBasePrice())},
            {"available", session.isSeatAvailable(
                seat->getRow(), seat->getNumber()
            )}
        });
    }

    return result;
}

// Создание JSON бронирования
json bookingToJson(const Booking& booking) {
    json tickets = json::array();

    for (const auto& ticket : booking.getTickets()) {
        tickets.push_back({
            {"ticket_id", ticket.getId()},
            {"session_id", ticket.getSessionId()},
            {"row", ticket.getRow()},
            {"seat_number", ticket.getSeatNumber()},
            {"price", ticket.getPrice()}
        });
    }

    return {
        {"id", booking.getId()},
        {"active", booking.isActive()},
        {"tickets", tickets}
    };
}

// Создание кинозала
std::shared_ptr<Hall> createHall(int id, const std::string& name) {
    auto hall = std::make_shared<Hall>(id, name);

    // 5 рядов по 8 мест.
    // Последний ряд — VIP.
    for (int row = 1; row <= 5; ++row) {
        for (int number = 1; number <= 8; ++number) {
            if (row == 5) {
                hall->addSeat(
                    std::make_shared<VipSeat>(row, number)
                );
            } else {
                hall->addSeat(
                    std::make_shared<StandardSeat>(row, number)
                );
            }
        }
    }

    return hall;
}

int main() {
    try {
        BookingManager manager;
        std::mutex managerMutex;

        // ---------------- ФИЛЬМЫ ----------------

        auto interstellar = std::make_shared<Movie>(
            1, "Interstellar", "Sci-fi", 169
        );

        auto dune = std::make_shared<Movie>(
            2, "Dune: Part Two", "Sci-fi", 166
        );

        auto inception = std::make_shared<Movie>(
            3, "Inception", "Thriller", 148
        );

        auto matrix = std::make_shared<Movie>(
            4, "The Matrix", "Action", 136
        );

        // ---------------- ЗАЛЫ ----------------

        auto hall1 = createHall(1, "Hall 1");
        auto hall2 = createHall(2, "Hall 2");

        // ---------------- СЕАНСЫ ----------------
        // У каждого сеанса собственная занятость мест.

        manager.addSession(std::make_shared<Session>(
            1, interstellar, hall1,
            "2026-12-20 12:00", 300.0
        ));

        manager.addSession(std::make_shared<Session>(
            2, interstellar, hall2,
            "2026-12-20 18:30", 350.0
        ));

        manager.addSession(std::make_shared<Session>(
            3, dune, hall1,
            "2026-12-20 15:00", 320.0
        ));

        manager.addSession(std::make_shared<Session>(
            4, dune, hall2,
            "2026-12-21 19:00", 380.0
        ));

        manager.addSession(std::make_shared<Session>(
            5, inception, hall1,
            "2026-12-21 12:30", 280.0
        ));

        manager.addSession(std::make_shared<Session>(
            6, inception, hall2,
            "2026-12-21 20:00", 330.0
        ));

        manager.addSession(std::make_shared<Session>(
            7, matrix, hall1,
            "2026-12-22 14:00", 250.0
        ));

        manager.addSession(std::make_shared<Session>(
            8, matrix, hall2,
            "2026-12-22 19:30", 300.0
        ));

        // ---------------- HTTP API ----------------

        httplib::Server server;

        // Проверка подключения
        server.Get("/api/health",
            [](const httplib::Request&, httplib::Response& res) {
                sendJson(res, {
                    {"status", "ok"},
                    {"message", "Cinema Booking API is running"}
                });
            }
        );

        // Получение всех сеансов
        server.Get("/api/sessions",
            [&](const httplib::Request&, httplib::Response& res) {
                std::lock_guard<std::mutex> lock(managerMutex);

                json result = json::array();

                for (const auto& entry : manager.getSessions()) {
                    result.push_back(sessionToJson(*entry.second));
                }

                sendJson(res, result);
            }
        );

        // Получение мест конкретного сеанса
        server.Get(R"(/api/sessions/(\d+)/seats)",
            [&](const httplib::Request& req, httplib::Response& res) {
                std::lock_guard<std::mutex> lock(managerMutex);

                int sessionId = std::stoi(req.matches[1]);

                const auto& sessions = manager.getSessions();
                auto it = sessions.find(sessionId);

                if (it == sessions.end()) {
                    sendJson(res, {{"error", "Session not found"}}, 404);
                    return;
                }

                sendJson(res, seatsToJson(*it->second));
            }
        );

        // Получение всех бронирований
        server.Get("/api/bookings",
            [&](const httplib::Request&, httplib::Response& res) {
                std::lock_guard<std::mutex> lock(managerMutex);

                json result = json::array();

                for (const auto& entry : manager.getBookings()) {
                    result.push_back(bookingToJson(entry.second));
                }

                sendJson(res, result);
            }
        );

        // Создание бронирования
        server.Post("/api/bookings",
            [&](const httplib::Request& req, httplib::Response& res) {
                try {
                    json body = json::parse(req.body);

                    if (!body.contains("session_id") ||
                        !body.contains("row") ||
                        !body.contains("seat_number")) {
                        sendJson(res, {
                            {"error", "Required fields: session_id, row, seat_number"}
                        }, 400);
                        return;
                    }

                    int sessionId = body.at("session_id").get<int>();
                    int row = body.at("row").get<int>();
                    int seatNumber = body.at("seat_number").get<int>();

                    std::lock_guard<std::mutex> lock(managerMutex);

                    int bookingId = manager.createBooking(
                        sessionId, row, seatNumber
                    );

                    const Booking& booking =
                        manager.getBookings().at(bookingId);

                    sendJson(res, {
                        {"message", "Booking created"},
                        {"booking", bookingToJson(booking)}
                    }, 201);

                } catch (const json::exception& e) {
                    sendJson(res, {{"error", e.what()}}, 400);
                } catch (const std::exception& e) {
                    sendJson(res, {{"error", e.what()}}, 400);
                }
            }
        );

        // Отмена бронирования
        server.Delete(R"(/api/bookings/(\d+))",
            [&](const httplib::Request& req, httplib::Response& res) {
                try {
                    int bookingId = std::stoi(req.matches[1]);

                    std::lock_guard<std::mutex> lock(managerMutex);

                    manager.cancelBooking(bookingId);

                    sendJson(res, {
                        {"message", "Booking cancelled"},
                        {"booking_id", bookingId}
                    });

                } catch (const std::exception& e) {
                    sendJson(res, {{"error", e.what()}}, 400);
                }
            }
        );

        std::cout << "====================================\n";
        std::cout << "       CINEMA BOOKING SERVER        \n";
        std::cout << "====================================\n";
        std::cout << "Films: 4\n";
        std::cout << "Sessions: 8\n";
        std::cout << "Server: http://localhost:8080\n";
        std::cout << "====================================\n";

        if (!server.listen("0.0.0.0", 8080)) {
            std::cerr << "Failed to start server on port 8080\n";
            return 1;
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
