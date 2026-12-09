#pragma once

#include "Board.h"
#include <string>

class Player {
private:
    std::string name;
    Board board;

public:
    Player(const std::string& playerName);
    std::string getName() const;
    void setName(const std::string& playerName);
    Board& getBoard();
};