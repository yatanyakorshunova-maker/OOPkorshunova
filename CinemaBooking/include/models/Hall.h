#pragma once
#include "models/Seat.h"
#include <memory>
#include <string>
#include <vector>

class Hall {
private:
    int id_;
    std::string name_;
    std::vector<std::shared_ptr<Seat>> seats_;

public:
    Hall(int id, std::string name);

    void addSeat(std::shared_ptr<Seat> seat);
    const Seat* findSeat(int row, int number) const;

    int getId() const;
    const std::string& getName() const;
    const std::vector<std::shared_ptr<Seat>>& getSeats() const;
};
