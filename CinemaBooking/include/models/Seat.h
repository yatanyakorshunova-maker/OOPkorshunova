#pragma once
#include <string>

class Seat {
private:
    int row_;
    int number_;

public:
    Seat(int row, int number);
    virtual ~Seat() = default;

    int getRow() const;
    int getNumber() const;
    std::string getId() const;

    virtual double getPrice(double basePrice) const = 0;
    virtual std::string getType() const = 0;
};
