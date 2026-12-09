#include "Ship.h"

Ship::Ship(int shipLength) {
    length = shipLength;
    hits = 0;
}

int Ship::getLength() const {
    return length;
}

void Ship::registerHit() {
    hits++;
}

bool Ship::isSunk() const {
    return hits == length;
}