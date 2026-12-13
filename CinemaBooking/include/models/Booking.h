#pragma once
#include "models/Ticket.h"
#include <vector>

class Booking {
private:
    int id_;
    std::vector<Ticket> tickets_;
    bool active_;

public:
    explicit Booking(int id);

    void addTicket(const Ticket& ticket);
    void cancel();

    int getId() const;
    const std::vector<Ticket>& getTickets() const;
    bool isActive() const;
};
