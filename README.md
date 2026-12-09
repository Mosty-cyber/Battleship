# Battleship

A C++ console game for one human player against the computer. Each player has a 6×6 board and one ship that occupies two squares. The first player to hit both squares of the opponent's ship wins.

## Build and run

Open the project folder in VS Code and select **Terminal → New Terminal**.
On macOS, run these commands from the folder containing `main.cpp`:

```bash
clang++ -std=c++17 -Wall -Wextra main.cpp Game.cpp Player.cpp Board.cpp Ship.cpp -o battleship
./battleship
```

The project uses C++17 and the C++ standard library.

## How to play

1. Enter your name.
2. Place your ship using a starting square and a direction. For example, `C3 V` occupies C3 and D3. `H` extends right and `V` extends down.
3. The computer places its ship randomly. Its location is hidden.
4. Enter an uppercase coordinate such as `B4` to fire. After a valid shot, the computer takes its turn unless you have already won.
5. An invalid coordinate or a repeated shot lets you try again. Enter `Q` at a placement or attack prompt to quit.

| Symbol | Meaning |
|---|---|
| `.` | An untried square |
| `S` | Part of your ship |
| `X` | A hit |
| `o` | A miss |

## Project structure

| Files | Responsibility |
|---|---|
| `Ship.h`, `Ship.cpp` | Store the ship's length and hit count and determine when it sinks. |
| `Board.h`, `Board.cpp` | Store the squares, validate placement, display the board, and process shots. |
| `Player.h`, `Player.cpp` | Keep each player's name and board together. |
| `Game.h`, `Game.cpp` | Set up both players, alternate turns, and announce the winner. |
| `main.cpp` | Initialize the random number generator and start the game. |
| `tests/board_test.cpp` | Check that firing twice at the same square cannot sink a ship. |

## Run the automated test

From the project folder, run:

```bash
clang++ -std=c++17 -Wall -Wextra tests/board_test.cpp Board.cpp Ship.cpp -o /tmp/battleship_board_test
/tmp/battleship_board_test
```

The test places a ship at B2 and B3. It fires at B2 twice and checks that the ship is still afloat. It then fires at B3 and checks that the ship sinks.

Expected final line:

```text
PASS: A repeated shot cannot sink the ship.
```