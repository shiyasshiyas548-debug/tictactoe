#include <iostream>
#include <array>
#include <limits>
using namespace std;

char board[3][3];
int scores[2] = {0, 0};

void resetBoard() {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            board[r][c] = '1' + r * 3 + c;
        }
    }
}

void displayBoard() {
    cout << "\n";
    cout << "  +-----------+\n";

    for (int r = 0; r < 3; r++) {
        cout << "  |";

        for (int c = 0; c < 3; c++) {
            char ch = board[r][c];

            if (ch == 'X')
                cout << " \033[31mX\033[0m |";
            else if (ch == 'O')
                cout << " \033[34mO\033[0m |";
            else
                cout << " " << ch << " |";
        }

        cout << "\n";

        if (r < 2)
            cout << "  +-----------+\n";
    }

    cout << "  +-----------+\n\n";
}

bool checkWin(char symbol) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    return false;
}

bool checkDraw() {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != 'X' && board[r][c] != 'O')
                return false;
        }
    }

    return true;
}

bool makeMove(int cell, char symbol) {
    if (cell < 1 || cell > 9) {
        cout << "  ✘ Enter a number between 1 and 9.\n";
        return false;
    }

    int row = (cell - 1) / 3;
    int col = (cell - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        cout << "  ✘ Cell already taken. Choose another.\n";
        return false;
    }

    board[row][col] = symbol;
    return true;
}

int aiChoose(char aiSymbol, char humanSymbol) {
    for (int i = 1; i <= 9; i++) {
        int row = (i - 1) / 3;
        int col = (i - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = aiSymbol;

            if (checkWin(aiSymbol))
                return i;

            board[row][col] = '1' + i - 1;
        }
    }

    for (int i = 1; i <= 9; i++) {
        int row = (i - 1) / 3;
        int col = (i - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = humanSymbol;

            if (checkWin(humanSymbol)) {
                board[row][col] = '1' + i - 1;
                return i;
            }

            board[row][col] = '1' + i - 1;
        }
    }

    if (board[1][1] != 'X' && board[1][1] != 'O')
        return 5;

    int corners[] = {1, 3, 7, 9};

    for (int cell : corners) {
        int row = (cell - 1) / 3;
        int col = (cell - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O')
            return cell;
    }

    for (int i = 1; i <= 9; i++) {
        int row = (i - 1) / 3;
        int col = (i - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O')
            return i;
    }

    return -1;
}

void printScores(const string& player1, const string& player2) {
    cout << "  ┌─────────────────────────┐\n";
    cout << "  │        SCOREBOARD       │\n";
    cout << "  ├─────────────────────────┤\n";
    cout << "  │  " << player1 << " (X): " << scores[0] << "\n";
    cout << "  │  " << player2 << " (O): " << scores[1] << "\n";
    cout << "  └─────────────────────────┘\n";
}

int main() {
    cout << "\033[2J\033[H";

    cout << "╔══════════════════════════════╗\n";
    cout << "║       TIC TAC TOE           ║\n";
    cout << "╚══════════════════════════════╝\n\n";

    cout << "  Select mode:\n";
    cout << "  1. Two Players\n";
    cout << "  2. Player vs AI\n";
    cout << "  Choice: ";

    int mode;
    cin >> mode;

    bool vsAI = (mode == 2);

    string player1, player2;

    cout << "  Enter Player 1 name (X): ";
    cin >> player1;

    if (vsAI) {
        player2 = "AI";
    } else {
        cout << "  Enter Player 2 name (O): ";
        cin >> player2;
    }

    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard();

        int turn = 0;
        bool gameRunning = true;

        cout << "\n  Board positions:\n";
        displayBoard();

        while (gameRunning) {
            char symbol = (turn == 0) ? 'X' : 'O';
            string currentPlayer = (turn == 0) ? player1 : player2;

            displayBoard();

            int cell = -1;

            if (vsAI && turn == 1) {
                cell = aiChoose('O', 'X');
                cout << "  " << player2 << " plays: " << cell << "\n";
                makeMove(cell, symbol);
            } else {
                bool validMove = false;

                while (!validMove) {
                    cout << "  " << currentPlayer << " (" << symbol
                         << "), enter cell (1-9): ";

                    if (!(cin >> cell)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "  ✘ Invalid input.\n";
                        continue;
                    }

                    validMove = makeMove(cell, symbol);
                }
            }

            if (checkWin(symbol)) {
                displayBoard();
                cout << "  🎉 " << currentPlayer << " (" << symbol << ") wins!\n\n";
                scores[turn]++;
                gameRunning = false;
            } else if (checkDraw()) {
                displayBoard();
                cout << "  🤝 It's a draw!\n\n";
                gameRunning = false;
            }

            turn = 1 - turn;
        }

        printScores(player1, player2);

        cout << "\n  Play again? (y/n): ";
        cin >> playAgain;
    }

    cout << "\n  Final Scores:\n";
    printScores(player1, player2);

    cout << "\n  Thanks for playing!\n";
    return 0;
}