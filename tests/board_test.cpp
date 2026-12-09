#include "../Board.h"
#include <cassert>
#include <iostream>

int main() {
    Board board;

    // Row 1 is B, column 1 is 2. A horizontal ship covers B2 and B3.
    bool placed = board.placeShip(1, 1, 'H');
    assert(placed);

    // First shot at B2 counts. The ship still has one untouched square.
    bool firstShot = board.fire("B2");
    assert(firstShot);
    assert(!board.shipIsSunk());

    // Shooting B2 again must leave the ship afloat.
    bool repeatedShot = board.fire("B2");
    assert(!repeatedShot);
    assert(!board.shipIsSunk());

    // Hitting B3 sinks the ship.
    bool finalShot = board.fire("B3");
    assert(finalShot);
    assert(board.shipIsSunk());

    std::cout << "PASS: A repeated shot cannot sink the ship.\n";
    return 0;
}