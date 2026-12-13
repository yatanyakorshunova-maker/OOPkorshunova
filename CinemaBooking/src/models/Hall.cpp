#include "models/Hall.h"

#include <stdexcept>
#include <utility>

Hall::Hall(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    if (id_ <= 0 || name_.empty()) {
        throw std::invalid_argument("Invalid hall data");
    }
}

void Hall::addSeat(std::shared_ptr<Seat> seat) {
    if (!seat) {
        throw std::invalid_argument("Seat cannot be null");
    }

    // В одном зале не должно быть двух мест с одинаковыми координатами.
    if (findSeat(seat->getRow(), seat->getNumber())) {
        throw std::invalid_argument("Seat already exists");
    }

    seats_.push_back(std::move(seat));
}

const Seat* Hall::findSeat(int row, int number) const {
    for (const std::shared_ptr<Seat>& seat : seats_) {
        if (seat->getRow() == row && seat->getNumber() == number) {
            return seat.get();
        }
    }

    return nullptr;
}

int Hall::getId() const {
    return id_;
}

const std::string& Hall::getName() const {
    return name_;
}

const std::vector<std::shared_ptr<Seat>>& Hall::getSeats() const {
    return seats_;
}
