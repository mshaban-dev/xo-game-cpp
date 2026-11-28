# XO (Tic-Tac-Toe) in C++

A two-player XO game for the terminal. I wrote it for my programming course to practise
2D arrays, pointers and splitting a program into functions.

## Play

```
g++ -std=c++17 -Wall -Wextra main.cpp -o xo
./xo
```

Player X goes first. Type the row and column (1 to 3) separated by a space, for example `2 3`.
A row, a column or a diagonal of three wins. A full board with no winner is a draw.

## How it is built

| Function | What it does |
|---|---|
| `initializeBoard` | fills the 3x3 board with spaces, using a pointer over the array |
| `displayBoard` | prints the board |
| `isValidMove` | rejects numbers outside the board and cells that are already taken |
| `checkWin` | checks the 3 rows, 3 columns and 2 diagonals for one player |
| `checkDraw` | true when no empty cell is left |
| `readMove` | reads the row and column, and survives bad input (see below) |

The game logic is in `game.hpp` so the tests can use it. `main.cpp` is only the game loop.

## Tests

```
g++ -std=c++17 -Wall -Wextra tests.cpp -o tests && ./tests
```

64 checks, no framework. They cover all 8 winning lines for both players, near misses,
a draw, a win on the very last move, every edge of `isValidMove`, and bad input.
I also ran them with `-fsanitize=address,undefined` and there were no reports.

## A bug I found in my first version

If you typed letters instead of numbers, `cin` went into a failed state and the loop
kept printing the board forever, because every read failed instantly. The same happened
when the input ended (Ctrl+D). I added `readMove`: it clears the error, throws the bad
line away and asks again, and it stops the game cleanly when the input is over.

## Things I know about

- A move is always entered as row then column, there is no "play again" and no score.
- It is two humans only. A computer player would be a good next step.
- The board size is a constant, but `checkWin` is still written for 3x3.

`original/xo_game_original.cpp` is my first version, kept so you can see what changed.
