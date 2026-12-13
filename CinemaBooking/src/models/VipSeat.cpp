#include "models/VipSeat.h"

double VipSeat::getPrice(double basePrice) const {
    return basePrice * 1.5;
}

std::string VipSeat::getType() const {
    return "VIP";
}
