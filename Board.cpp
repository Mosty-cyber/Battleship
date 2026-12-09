#include "Board.h"
#include <iostream>

Board::Board() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            squares[row][col] = '.';
        }
    }
}

bool Board::validCell(const std::string& cell) {
    return cell.size() == 2 &&
           cell[0] >= 'A' && cell[0] <= 'F' &&
           cell[1] >= '1' && cell[1] <= '6';
}

bool Board::placeShip(int row, int col, char direction) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    int rowStep = 0;
    int colStep = 0;

    if (direction == 'H') {
        colStep = 1;
    } else if (direction == 'V') {
        rowStep = 1;
    } else {
        return false;
    }

    int lastRow = row + (ship.getLength() - 1) * rowStep;
    int lastCol = col + (ship.getLength() - 1) * colStep;

    if (lastRow >= SIZE || lastCol >= SIZE) {
        return false;
    }

    for (int i = 0; i < ship.getLength(); i++) {
        squares[row + i * rowStep][col + i * colStep] = 'S';
    }

    return true;
}

void Board::print(bool showShip) const {
    std::cout << "  1 2 3 4 5 6\n";

    for (int row = 0; row < SIZE; row++) {
        char rowLetter = 'A' + row;
        std::cout << rowLetter;

        for (int col = 0; col < SIZE; col++) {
            char square = squares[row][col];

            if (square == 'S' && !showShip) {
                std::cout << " .";
            } else {
                std::cout << ' ' << square;
            }
        }

        std::cout << '\n';
    }
}

bool Board::fire(const std::string& target) {
    if (!validCell(target)) {
        std::cout << "Invalid square. Try A1 to F6.\n";
        return false;
    }

    int row = target[0] - 'A';
    int col = target[1] - '1';
    char square = squares[row][col];

    if (square == 'X' || square == 'o') {
        std::cout << "Already tried. Choose another square.\n";
        return false;
    }

    if (square == 'S') {
        squares[row][col] = 'X';
        ship.registerHit();
        std::cout << "Hit!\n";
    } else {
        squares[row][col] = 'o';
        std::cout << "Miss!\n";
    }

    return true;
}

bool Board::shipIsSunk() const {
    return ship.isSunk();
}