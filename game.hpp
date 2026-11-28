// game.hpp - the board logic for my XO (tic-tac-toe) game.
// I moved these functions out of main.cpp so tests.cpp can call them
// without playing a whole game by hand.
#ifndef GAME_HPP
#define GAME_HPP

#include <iostream>
#include <limits>

const int SIZE = 3;

inline void initializeBoard(char board[SIZE][SIZE]) {
    // pointer walk over the 2D array, same idea as the original
    char *p = &board[0][0];
    for (int i = 0; i < SIZE * SIZE; i++)
        *(p + i) = ' ';
}

inline void displayBoard(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            std::cout << " " << board[i][j] << " ";
            if (j < SIZE - 1) std::cout << "|";
        }
        std::cout << std::endl;
        if (i < SIZE - 1) std::cout << "---+---+---" << std::endl;
    }
}

// row and col are 0-based here (main subtracts 1 from what the player types)
inline bool isValidMove(const char board[SIZE][SIZE], int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return false;
    if (board[row][col] != ' ')
        return false;
    return true;
}

inline bool checkWin(const char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

inline bool checkDraw(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

// Reads two numbers. Returns false only when the input is finished (EOF).
// If the player types letters, it clears the error, throws the bad line
// away and returns true with row = col = -1, which isValidMove rejects.
inline bool readMove(std::istream& in, int& row, int& col) {
    if (in >> row >> col)
        return true;
    if (in.eof())
        return false;
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    row = -1;
    col = -1;
    return true;
}

#endif
