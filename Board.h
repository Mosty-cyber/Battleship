#pragma once

#include "Ship.h"
#include <string>

class Board {
public:
    static const int SIZE = 6;

    Board();
    static bool validCell(const std::string& cell);
    bool placeShip(int row, int col, char direction);
    void print(bool showShip) const;
    bool fire(const std::string& target);
    bool shipIsSunk() const;

private:
    char squares[SIZE][SIZE];
    Ship ship{2};
};
