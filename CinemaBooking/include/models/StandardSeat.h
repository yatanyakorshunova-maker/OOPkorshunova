#pragma once
#include "models/Seat.h"

class StandardSeat : public Seat {
public:
    using Seat::Seat;
    double getPrice(double basePrice) const override;
    std::string getType() const override;
};
