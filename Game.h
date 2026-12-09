#pragma once

#include "Player.h"

class Game {
private:
    Player human{"Player"};
    Player computer{"Computer"};
    bool computerTried[Board::SIZE][Board::SIZE] = {};

    bool placeHumanShip();
    void placeComputerShip();
    bool takeHumanTurn();
    void takeComputerTurn();

public:
    void run();
};