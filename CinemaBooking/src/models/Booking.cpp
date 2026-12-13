#include "models/Booking.h"
#include <stdexcept>

Booking::Booking(int id) : id_(id), active_(true) {
    if (id_ <= 0) throw std::invalid_argument("Booking ID must be positive");
}

void Booking::addTicket(const Ticket& ticket) {
    if (!active_) throw std::runtime_error("Cannot add ticket to cancelled booking");
    tickets_.push_back(ticket);
}

void Booking::cancel() {
    if (!active_) throw std::runtime_error("Booking is already cancelled");
    active_ = false;
}

int Booking::getId() const { return id_; }
const std::vector<Ticket>& Booking::getTickets() const { return tickets_; }
bool Booking::isActive() const { return active_; }
