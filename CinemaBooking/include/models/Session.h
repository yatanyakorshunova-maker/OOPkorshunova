#pragma once
#include "models/Hall.h"
#include "models/Movie.h"
#include <memory>
#include <set>
#include <string>

class Session {
private:
    int id_;
    std::shared_ptr<const Movie> movie_;
    std::shared_ptr<const Hall> hall_;
    std::string dateTime_;
    double basePrice_;
    std::set<std::string> occupiedSeats_;

public:
    Session(int id, std::shared_ptr<const Movie> movie,
            std::shared_ptr<const Hall> hall, std::string dateTime,
            double basePrice);

    bool isSeatAvailable(int row, int number) const;
    void occupySeat(int row, int number);
    void releaseSeat(int row, int number);

    int getId() const;
    const Movie& getMovie() const;
    const Hall& getHall() const;
    const std::string& getDateTime() const;
    double getBasePrice() const;
    const std::set<std::string>& getOccupiedSeats() const;
};
