#include <iostream>
using namespace std;

char board[3][3];

void resetBoard() {
    char value = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = value++;
        }
    }
}

void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

int main() {
    char playAgain;

    do {
        resetBoard();

        char player = 'X';
        int choice;
        int moves = 0;
        bool gameOver = false;

        cout << "\n===== TIC TAC TOE =====\n";
        cout << "Player 1: X | Player 2: O\n";

        while (!gameOver && moves < 9) {
            displayBoard();

            cout << "Player " << player << ", enter position (1-9): ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (choice < 1 || choice > 9) {
                cout << "Choose a position from 1 to 9.\n";
                continue;
            }

            int row = (choice - 1) / 3;
            int col = (choice - 1) % 3;

            if (board[row][col] == 'X' || board[row][col] == 'O') {
                cout << "Position already occupied!\n";
                continue;
            }

            board[row][col] = player;
            moves++;

            if (checkWin(player)) {
                displayBoard();
                cout << "Player " << player << " wins!\n";
                gameOver = true;
            } else if (moves == 9) {
                displayBoard();
                cout << "It's a draw!\n";
                gameOver = true;
            } else {
                player = (player == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');

    cout << "\nThank you for playing!\n";
    return 0;
}
