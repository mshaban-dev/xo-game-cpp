#include <iostream>
#include "game.hpp"
using namespace std;

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = 'X';
    int row, col;

    initializeBoard(board);

    while (true) {
        displayBoard(board);
        cout << "Player " << currentPlayer << " enter row and column (1-3): ";

        if (!readMove(cin, row, col)) {
            cout << endl << "Input ended, game stopped." << endl;
            return 0;
        }

        row--;
        col--;

        if (!isValidMove(board, row, col)) {
            cout << "Invalid move" << endl;
            continue;
        }

        board[row][col] = currentPlayer;

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "Player " << currentPlayer << " wins" << endl;
            break;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            cout << "Draw" << endl;
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}
