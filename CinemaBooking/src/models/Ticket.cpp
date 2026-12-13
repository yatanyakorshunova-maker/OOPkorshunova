#include "models/Ticket.h"
#include <stdexcept>

Ticket::Ticket(int id, int sessionId, int row, int seatNumber, double price)
    : id_(id), sessionId_(sessionId), row_(row), seatNumber_(seatNumber), price_(price) {
    if (id_ <= 0 || sessionId_ <= 0 || row_ <= 0 || seatNumber_ <= 0 || price_ <= 0) {
        throw std::invalid_argument("Invalid ticket data");
    }
}

int Ticket::getId() const { return id_; }
int Ticket::getSessionId() const { return sessionId_; }
int Ticket::getRow() const { return row_; }
int Ticket::getSeatNumber() const { return seatNumber_; }
double Ticket::getPrice() const { return price_; }
