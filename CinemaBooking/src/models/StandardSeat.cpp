#include "models/StandardSeat.h"

double StandardSeat::getPrice(double basePrice) const {
    return basePrice;
}

std::string StandardSeat::getType() const {
    return "Standard";
}
