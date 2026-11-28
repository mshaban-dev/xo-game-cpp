#include <iostream>
using namespace std;

void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
bool isValidMove(char board[3][3], int row, int col);
bool checkWin(char board[3][3], char player);
bool checkDraw(char board[3][3]);

int main() {
    char board[3][3];
    char currentPlayer = 'X';
    int row, col;

    initializeBoard(board);

    while (true) {
        displayBoard(board);
        cout << "Player " << currentPlayer << " enter row and column (1-3): ";
        cin >> row >> col;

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

void initializeBoard(char board[3][3]) {
    char *p = &board[0][0];
    for (int i = 0; i < 9; i++)
        *(p + i) = ' ';
}

void displayBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";
            if (j < 2) cout << "|";
        }
        cout << endl;
        if (i < 2) cout << "---+---+---" << endl;
    }
}

bool isValidMove(char board[3][3], int row, int col) {
    if (row < 0 || row > 2 || col < 0 || col > 2)
        return false;
    if (board[row][col] != ' ')
        return false;
    return true;
}

bool checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

bool checkDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}
