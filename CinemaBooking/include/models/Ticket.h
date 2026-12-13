#pragma once
#include <string>

class Ticket {
private:
    int id_;
    int sessionId_;
    int row_;
    int seatNumber_;
    double price_;

public:
    Ticket(int id, int sessionId, int row, int seatNumber, double price);

    int getId() const;
    int getSessionId() const;
    int getRow() const;
    int getSeatNumber() const;
    double getPrice() const;
};
