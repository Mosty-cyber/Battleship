#include "Player.h"

Player::Player(const std::string& playerName) {
    name = playerName;
}

std::string Player::getName() const {
    return name;
}

void Player::setName(const std::string& playerName) {
    name = playerName;
}

Board& Player::getBoard() {
    return board;
}