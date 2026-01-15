# Multi-Player Tic-Tac-Toe

## Description
An advanced version of Tic-Tac-Toe designed for 3 to 7 players on a customizable game board. This project moves beyond the standard $3 \times 3$ grid, allowing for dynamic board dimensions and complex win-state detection.

## Key Features
* **3-7 Player Support:** Accommodates a large group of players, each assigned a unique character piece ('z' through 't').
* **Customizable Grid:** Supports board dimensions ranging from $4 \times 4$ up to $10 \times 15$.
* **Visual Win Highlighting:** When a player wins, the winning line is automatically capitalized on the board for easy identification.
* **Robust Input Validation:** Includes custom functions for name formatting (proper capitalization) and coordinate verification (e.g., A1, B5).
* **Statistics Tracking:** Maintains a running tally of wins, losses, and draws for every player across multiple games.

## Technical Skills Used
* **Concepts:** Object-Oriented Programming (OOP) and 2D Array manipulation.
* **Logic:** Pattern matching for horizontal, vertical, and diagonal wins.
* **C++ Features:** Structs, Classes, and `iomanip` for formatted board rendering.

## How to Run
1. Compile: `g++ "General TicTacToe.cpp" -o TicTacToe`
2. Run: `./TicTacToe`