
#include <iostream>
#include <cstdlib>
#include <windows.h>
using namespace std;

// COLORS
void color(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// GLOBAL VARIABLES
char board[9];

int gamesPlayed = 0;
int playerXWins = 0;
int playerOWins = 0;
int draws = 0;

int winningPositions[8][3] =
{
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

int winLine[3] = {-1, -1, -1};

// FUNCTION PROTOTYPES
void welcomeScreen();
void initializeBoard();
void displayBoard();
void makeMove(char player);
bool checkWinner(char player);
bool checkDraw();
void playGame();
void displayStatistics();
void displayScoreboard();
void pauseGame();

// MAIN FUNCTION
int main()
{
    char choice;

    welcomeScreen();

    do
    {
        playGame();

        color(14);
        cout << "\n  Do you want another match? (Y/N): ";
        color(7);
        cin >> choice;

    } while (choice == 'Y' || choice == 'y');

    system("cls");

    color(11);
    cout << "\n";
    cout << "  =====================================\n";
    cout << "         THANK YOU FOR PLAYING!\n";
    cout << "  =====================================\n";

    displayStatistics();

    color(7);

    return 0;
}

// WELCOME SCREEN
void welcomeScreen()
{
    system("cls");

    color(11);
    cout << "\n";
    cout << "  =========================================\n";
    cout << "          TIC - TAC - TOE CHAMPIONS\n";
    cout << "             ULTIMATE EDITION\n";
    cout << "  =========================================\n";

    color(14);
    cout << "\n                X  VS  O\n";

    color(12);
    cout << "\n           PLAYER X - RED\n";

    color(9);
    cout << "           PLAYER O - BLUE\n";

    color(10);
    cout << "\n       THINK SMART. PLAY TO WIN!\n";

    color(7);
    cout << "\n       Press ENTER to start...";
    cin.get();
}

// INITIALIZE BOARD
void initializeBoard()
{
    for (int i = 0; i < 9; i++)
    {
        board[i] = '1' + i;
    }

    for (int i = 0; i < 3; i++)
    {
        winLine[i] = -1;
    }
}

// SCOREBOARD
void displayScoreboard()
{
    color(12);
    cout << "  X WINS: " << playerXWins;

    color(9);
    cout << "     O WINS: " << playerOWins;

    color(14);
    cout << "     DRAWS: " << draws << "\n";

    color(7);
}

// DISPLAY BOARD
void displayBoard()
{
    system("cls");

    color(11);
    cout << "\n";
    cout << "  =================================\n";
    cout << "       TIC - TAC - TOE CHAMPIONS\n";
    cout << "  =================================\n\n";

    displayScoreboard();

    color(14);
    cout << "\n             GAME BOARD\n\n";

    for (int i = 0; i < 9; i++)
    {
        bool winningCell = false;

        for (int j = 0; j < 3; j++)
        {
            if (winLine[j] == i)
                winningCell = true;
        }

        if (winningCell)
            color(10);
        else if (board[i] == 'X')
            color(12);
        else if (board[i] == 'O')
            color(9);
        else
            color(7);

        cout << " " << board[i] << " ";

        color(11);

        if (i % 3 != 2)
            cout << "| ";
        else
            cout << "\n";

        if (i == 2 || i == 5)
        {
            cout << "---+---+-----\n";
        }
    }

    color(7);
    cout << "\n";
}

// PAUSE GAME
void pauseGame()
{
    char choice;

    color(14);
    cout << "\n  =================================\n";
    cout << "             GAME PAUSED!\n";
    cout << "  =================================\n";

    cout << "\n  Press P to resume: ";

    do
    {
        cin >> choice;
    }
    while (choice != 'P' && choice != 'p');

    color(10);
    cout << "\n  GAME RESUMED!\n";

    system("pause");

    color(7);
}

// MAKE A MOVE
void makeMove(char player)
{
    int position;
    char input;

    while (true)
    {
        if (player == 'X')
            color(12);
        else
            color(9);

        cout << "\n  PLAYER " << player;
        cout << ", ENTER POSITION (1-9) OR P TO PAUSE: ";

        color(7);
        cin >> input;

        // PAUSE FEATURE
        if (input == 'P' || input == 'p')
        {
            pauseGame();
            continue;
        }

        // CHECK NUMBER INPUT
        if (input < '0' || input > '9')
        {
            color(12);
            cout << "\n  Invalid input! Enter a number.\n";
            continue;
        }

        position = input - '0';

        if (position < 1 || position > 9)
        {
            color(12);
            cout << "\n  Choose a position between 1 and 9!\n";
        }
        else if (board[position - 1] == 'X' ||
                 board[position - 1] == 'O')
        {
            color(14);
            cout << "\n  Position already occupied! Try again.\n";
        }
        else
        {
            board[position - 1] = player;
            break;
        }
    }
}

// CHECK WINNER
bool checkWinner(char player)
{
    for (int i = 0; i < 8; i++)
    {
        if (board[winningPositions[i][0]] == player &&
            board[winningPositions[i][1]] == player &&
            board[winningPositions[i][2]] == player)
        {
            for (int j = 0; j < 3; j++)
            {
                winLine[j] = winningPositions[i][j];
            }

            return true;
        }
    }

    return false;
}

// CHECK DRAW
bool checkDraw()
{
    for (int i = 0; i < 9; i++)
    {
        if (board[i] != 'X' && board[i] != 'O')
            return false;
    }

    return true;
}

// DISPLAY STATISTICS
void displayStatistics()
{
    color(11);
    cout << "\n  =====================================\n";
    cout << "             GAME STATISTICS\n";
    cout << "  =====================================\n";

    color(14);
    cout << "\n  TOTAL MATCHES: " << gamesPlayed;

    color(12);
    cout << "\n  PLAYER X WINS: " << playerXWins;

    color(9);
    cout << "\n  PLAYER O WINS: " << playerOWins;

    color(10);
    cout << "\n  TOTAL DRAWS: " << draws;

    color(11);
    cout << "\n  =====================================\n";

    color(7);
}

// MAIN GAME FUNCTION
void playGame()
{
    char currentPlayer = 'X';

    initializeBoard();

    gamesPlayed++;

    while (true)
    {
        displayBoard();

        makeMove(currentPlayer);

        if (checkWinner(currentPlayer))
        {
            if (currentPlayer == 'X')
                playerXWins++;
            else
                playerOWins++;

            displayBoard();

            color(10);
            cout << "\n  =================================\n";
            cout << "        CONGRATULATIONS!\n";
            cout << "        PLAYER " << currentPlayer << " WINS!\n";
            cout << "  =================================\n";

            break;
        }

        if (checkDraw())
        {
            draws++;

            displayBoard();

            color(14);
            cout << "\n  =================================\n";
            cout << "             IT'S A DRAW!\n";
            cout << "  =================================\n";

            break;
        }

        // SWITCH PLAYERS
        if (currentPlayer == 'X')
            currentPlayer = 'O';
        else
            currentPlayer = 'X';
    }

    color(7);
}
