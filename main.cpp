#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>

#include "Ship.h"

#include "Board.h"

class Player {
private:
    std::string name;
    Board board;

public:
    Player(const std::string& playerName) {
        name = playerName;
    }

    std::string getName() const {
        return name;
    }

    void setName(const std::string& playerName) {
        name = playerName;
    }

    Board& getBoard() {
        return board;
    }
};

class Game {
private:
    Player human{"Player"};
    Player computer{"Computer"};

    // All entries start false. Each becomes true after a computer shot.
    bool computerTried[Board::SIZE][Board::SIZE] = {};

    bool placeHumanShip() {
        std::cout << "\nYour ship is 2 squares long.\n";
        std::cout << "H = right, V = down. Use uppercase letters.\n";
        human.getBoard().print(true);

        while (true) {
            std::cout << "Place your ship (example B2 H), or Q to quit: ";

            std::string line;
            if (!std::getline(std::cin, line) || line == "Q") {
                return false;
            }

            std::istringstream input(line);
            std::string cell;
            std::string direction;
            std::string extra;
            input >> cell >> direction >> extra;

            if (!Board::validCell(cell) ||
                (direction != "H" && direction != "V") ||
                !extra.empty()) {
                std::cout << "Use a square and a direction, for example B2 H.\n";
                continue;
            }

            int row = cell[0] - 'A';
            int col = cell[1] - '1';

            if (human.getBoard().placeShip(row, col, direction[0])) {
                return true;
            }

            std::cout << "Your ship goes off the board. Try again.\n";
        }
    }

    void placeComputerShip() {
        bool placed = false;

        while (!placed) {
            int row = std::rand() % Board::SIZE;
            int col = std::rand() % Board::SIZE;
            char direction = (std::rand() % 2 == 0) ? 'H' : 'V';

            placed = computer.getBoard().placeShip(row, col, direction);
        }
    }

    bool takeHumanTurn() {
        while (true) {
            std::cout << "\nEnter a square to attack, or Q to quit: ";

            std::string target;
            if (!std::getline(std::cin, target) || target == "Q") {
                return false;
            }

            // An invalid or repeated shot lets the player try again.
            if (computer.getBoard().fire(target)) {
                return true;
            }
        }
    }

    void takeComputerTurn() {
        int row;
        int col;

        do {
            row = std::rand() % Board::SIZE;
            col = std::rand() % Board::SIZE;
        } while (computerTried[row][col]);

        computerTried[row][col] = true;

        std::string target;
        target += static_cast<char>('A' + row);
        target += static_cast<char>('1' + col);

        std::cout << "Computer fires at " << target << ": ";
        human.getBoard().fire(target);
    }

public:
    void run() {
        std::cout << "Welcome to Battleship!\n";
        std::cout << "Enter your name: ";

        std::string name;
        if (!std::getline(std::cin, name)) {
            return;
        }
        if (!name.empty()) {
            human.setName(name);
        }

        if (!placeHumanShip()) {
            std::cout << "Goodbye!\n";
            return;
        }

        placeComputerShip();

        std::cout << "\n" << human.getName()
                  << " vs " << computer.getName() << '\n';
        std::cout << "S = your ship, X = hit, o = miss, . = untried\n";

        while (true) {
            std::cout << "\nYour board:\n";
            human.getBoard().print(true);

            std::cout << "\nComputer's board:\n";
            computer.getBoard().print(false);

            if (!takeHumanTurn()) {
                std::cout << "Goodbye!\n";
                return;
            }

            if (computer.getBoard().shipIsSunk()) {
                computer.getBoard().print(false);
                std::cout << human.getName() << ", you win!\n";
                return;
            }

            takeComputerTurn();

            if (human.getBoard().shipIsSunk()) {
                human.getBoard().print(true);
                std::cout << "Computer wins!\n";
                return;
            }
        }
    }
};

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Game game;
    game.run();

    return 0;
}