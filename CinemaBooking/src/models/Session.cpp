#include "models/Session.h"
#include <stdexcept>
#include <utility>

Session::Session(int id, std::shared_ptr<const Movie> movie,
                 std::shared_ptr<const Hall> hall, std::string dateTime,
                 double basePrice)
    : id_(id), movie_(std::move(movie)), hall_(std::move(hall)),
      dateTime_(std::move(dateTime)), basePrice_(basePrice) {
    if (id_ <= 0 || !movie_ || !hall_ || dateTime_.empty() || basePrice_ <= 0) {
        throw std::invalid_argument("Invalid session data");
    }
}

bool Session::isSeatAvailable(int row, int number) const {
    if (!hall_->findSeat(row, number)) return false;
    const std::string seatId = std::to_string(row) + "-" + std::to_string(number);
    return occupiedSeats_.count(seatId) == 0;
}

void Session::occupySeat(int row, int number) {
    if (!hall_->findSeat(row, number)) throw std::invalid_argument("Seat does not exist");
    if (!isSeatAvailable(row, number)) throw std::runtime_error("Seat is already occupied");
    occupiedSeats_.insert(std::to_string(row) + "-" + std::to_string(number));
}

void Session::releaseSeat(int row, int number) {
    const std::string seatId = std::to_string(row) + "-" + std::to_string(number);
    if (occupiedSeats_.erase(seatId) == 0) {
        throw std::runtime_error("Seat is not occupied");
    }
}

int Session::getId() const { return id_; }
const Movie& Session::getMovie() const { return *movie_; }
const Hall& Session::getHall() const { return *hall_; }
const std::string& Session::getDateTime() const { return dateTime_; }
double Session::getBasePrice() const { return basePrice_; }
const std::set<std::string>& Session::getOccupiedSeats() const { return occupiedSeats_; }
