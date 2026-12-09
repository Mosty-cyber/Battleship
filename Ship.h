#pragma once

class Ship {
private:
    int length;
    int hits;

public:
    Ship(int shipLength);
    int getLength() const;
    void registerHit();
    bool isSunk() const;
};