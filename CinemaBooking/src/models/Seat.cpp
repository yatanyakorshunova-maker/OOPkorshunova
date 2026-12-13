#include "models/Seat.h"
#include <stdexcept>

Seat::Seat(int row, int number) : row_(row), number_(number) {
    if (row_ <= 0 || number_ <= 0) {
        throw std::invalid_argument("Seat row and number must be positive");
    }
}

int Seat::getRow() const { return row_; }
int Seat::getNumber() const { return number_; }

std::string Seat::getId() const {
    return std::to_string(row_) + "-" + std::to_string(number_);
}
