// tests.cpp - no framework, just a tiny CHECK macro.
// Build: g++ -std=c++17 -Wall -Wextra tests.cpp -o tests && ./tests
#include <iostream>
#include <sstream>
#include <cstring>
#include "game.hpp"

static int passed = 0, failed = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (cond) passed++;                                                \
        else { failed++; std::cout << "FAIL line " << __LINE__ << ": " #cond << std::endl; } \
    } while (0)

// build a board from 9 chars, row by row, e.g. "XXXOO    "
static void fill(char b[SIZE][SIZE], const char* s) {
    for (int i = 0; i < 9; i++) b[i / 3][i % 3] = s[i];
}

int main() {
    char b[SIZE][SIZE];

    // initializeBoard
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) b[i][j] = 'Z';
    initializeBoard(b);
    bool allEmpty = true;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (b[i][j] != ' ') allEmpty = false;
    CHECK(allEmpty);
    CHECK(!checkDraw(b));
    CHECK(!checkWin(b, 'X'));
    CHECK(!checkWin(b, 'O'));

    // every row, column and both diagonals win, for both players
    const char* wins[8] = {
        "XXX      ", "   XXX   ", "      XXX",
        "X  X  X  ", " X  X  X ", "  X  X  X",
        "X   X   X", "  X X X  "};
    for (int w = 0; w < 8; w++) {
        fill(b, wins[w]);
        CHECK(checkWin(b, 'X'));
        CHECK(!checkWin(b, 'O'));
        char o[10];
        for (int i = 0; i < 9; i++) o[i] = (wins[w][i] == 'X') ? 'O' : ' ';
        o[9] = '\0';
        fill(b, o);
        CHECK(checkWin(b, 'O'));
        CHECK(!checkWin(b, 'X'));
    }

    // near misses must not win
    fill(b, "XX OO    ");   CHECK(!checkWin(b, 'X')); CHECK(!checkWin(b, 'O'));
    fill(b, "XOX XO   ");   CHECK(!checkWin(b, 'X'));
    fill(b, "XXOOOXXOX");   CHECK(!checkWin(b, 'X')); CHECK(!checkWin(b, 'O'));

    // draw: full board with no winner
    fill(b, "XXOOOXXOX");   CHECK(checkDraw(b));
    // full board where X wins on the last move: it is a win AND the board is full.
    // main checks the win first, so this prints "wins" and not "Draw".
    fill(b, "XOXOXOOXX");   CHECK(checkDraw(b)); CHECK(checkWin(b, 'X'));
    // one empty cell is not a draw
    fill(b, "XXOOOXXO ");   CHECK(!checkDraw(b));

    // isValidMove
    fill(b, "X        ");
    CHECK(!isValidMove(b, 0, 0));     // taken
    CHECK(isValidMove(b, 0, 1));
    CHECK(isValidMove(b, 2, 2));
    CHECK(!isValidMove(b, -1, 0));
    CHECK(!isValidMove(b, 0, -1));
    CHECK(!isValidMove(b, 3, 0));
    CHECK(!isValidMove(b, 0, 3));
    CHECK(!isValidMove(b, 100, 100));

    // readMove: normal input, bad input (the original looped forever here), EOF
    int r = 0, c = 0;
    { std::istringstream in("2 3\n");  CHECK(readMove(in, r, c)); CHECK(r == 2 && c == 3); }
    { std::istringstream in("abc\n");  CHECK(readMove(in, r, c)); CHECK(r == -1 && c == -1); }
    { std::istringstream in("1 x\n"); CHECK(readMove(in, r, c)); CHECK(r == -1 && c == -1); }
    { std::istringstream in("abc\n2 2\n");
      CHECK(readMove(in, r, c));       // bad line is thrown away...
      CHECK(readMove(in, r, c));       // ...and the next line still works
      CHECK(r == 2 && c == 2); }
    { std::istringstream in("");       CHECK(!readMove(in, r, c)); }
    { std::istringstream in("1");      CHECK(!readMove(in, r, c)); }

    std::cout << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}
