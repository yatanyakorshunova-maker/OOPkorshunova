#pragma once

#include "models/Booking.h"

#include <sqlite3.h>
#include <string>
#include <vector>

struct StoredTicket {
    int bookingId;
    int ticketId;
    int sessionId;
    int row;
    int seatNumber;
    double price;
    bool active;
};

class Database {
private:
    sqlite3* db_ = nullptr;

    void execute(const std::string& sql);

public:
    explicit Database(const std::string& filename = "cinema.db");
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void saveBooking(const Booking& booking);
    void cancelBooking(int bookingId);
    std::vector<StoredTicket> loadTickets();
};