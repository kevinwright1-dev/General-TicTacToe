#include <iostream>
#include <iomanip>
using namespace std;

struct Player
{
    string firstName;
    string lastName;
    char piece;
    int wins = 0;
    int losses = 0;
    int draws = 0;
};

class TicTacToe
{
private:
    char board[10][15];
    Player players[7];
    int numPlayers;
    int currentPlayerIndex;
    int totalGames = 0;
    int numRows, numCols;
    bool gameWon = false;
    bool gameDraw = false;
    int movesCount = 0;
    const char pieces[7] = {'z', 'y', 'x', 'w', 'v', 'u', 't'};
    int previousGameStarter = 0; // Track who started the previous game

    void markCompletedWins(char currentPiece, char upperPiece, bool capital[10][15])
    {
        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                if (board[row][col] == currentPiece || board[row][col] == upperPiece)
                {
                    if (col <= numCols - 3)
                    {
                        if (board[row][col] == currentPiece &&
                            board[row][col+1] == currentPiece &&
                            board[row][col+2] == currentPiece)
                        {
                            capital[row][col] = true;
                            capital[row][col+1] = true;
                            capital[row][col+2] = true;
                        }
                    }

                    if (row <= numRows - 3)
                    {
                        if (board[row][col] == currentPiece &&
                            board[row+1][col] == currentPiece &&
                            board[row+2][col] == currentPiece)
                        {
                            capital[row][col] = true;
                            capital[row+1][col] = true;
                            capital[row+2][col] = true;
                        }
                    }

                    if (row <= numRows - 3 && col <= numCols - 3)
                    {
                        if (board[row][col] == currentPiece &&
                            board[row+1][col+1] == currentPiece &&
                            board[row+2][col+2] == currentPiece)
                        {
                            capital[row][col] = true;
                            capital[row+1][col+1] = true;
                            capital[row+2][col+2] = true;
                        }
                    }

                    if (row <= numRows - 3 && col >= 2)
                    {
                        if (board[row][col] == currentPiece &&
                            board[row+1][col-1] == currentPiece &&
                            board[row+2][col-2] == currentPiece)
                        {
                            capital[row][col] = true;
                            capital[row+1][col-1] = true;
                            capital[row+2][col-2] = true;
                        }
                    }
                }
            }
        }
    }

    void markGapPatterns(char currentPiece, char upperPiece, bool capital[10][15])
    {
        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                if (board[row][col] == currentPiece || board[row][col] == upperPiece)
                {
                    if (col <= numCols - 3)
                    {
                        if (board[row][col] == currentPiece && board[row][col+1] == currentPiece && board[row][col+2] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row][col+1] = true;
                            capital[row][col+2] = true;
                        }
                        if (board[row][col] == currentPiece && board[row][col+2] == currentPiece && board[row][col+1] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row][col+1] = true;
                            capital[row][col+2] = true;
                        }
                    }

                    if (row <= numRows - 3)
                    {
                        if (board[row][col] == currentPiece && board[row+1][col] == currentPiece && board[row+2][col] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col] = true;
                            capital[row+2][col] = true;
                        }
                        if (board[row][col] == currentPiece && board[row+2][col] == currentPiece && board[row+1][col] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col] = true;
                            capital[row+2][col] = true;
                        }
                    }

                    if (row <= numRows - 3 && col <= numCols - 3)
                    {
                        if (board[row][col] == currentPiece && board[row+1][col+1] == currentPiece && board[row+2][col+2] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col+1] = true;
                            capital[row+2][col+2] = true;
                        }
                        if (board[row][col] == currentPiece && board[row+2][col+2] == currentPiece && board[row+1][col+1] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col+1] = true;
                            capital[row+2][col+2] = true;
                        }
                    }

                    if (row <= numRows - 3 && col >= 2)
                    {
                        if (board[row][col] == currentPiece && board[row+1][col-1] == currentPiece && board[row+2][col-2] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col-1] = true;
                            capital[row+2][col-2] = true;
                        }
                        if (board[row][col] == currentPiece && board[row+2][col-2] == currentPiece && board[row+1][col-1] == ' ')
                        {
                            capital[row][col] = true;
                            capital[row+1][col-1] = true;
                            capital[row+2][col-2] = true;
                        }
                    }
                }
            }
        }
    }

public:

    void setupPlayers()
    {
        cout << "Enter number of players (3-7): ";
        cin >> numPlayers;

        while (cin.fail() || numPlayers < 3 || numPlayers > 7)
        {
            cout << "Invalid number of players. Please enter a number between 3 and 7: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> numPlayers;
        }
        cin.ignore(1000, '\n');

        for (int i = 0; i < numPlayers; i++)
        {
            cout << "Enter player " << (i + 1) << "'s full name (first and last name only): ";
            string fullName;
            getline(cin, fullName);

            while (!isValidName(fullName))
            {
                cout << "Invalid name. Please Retry: ";
                getline(cin, fullName);
            }

            checkName(fullName, players[i].firstName, players[i].lastName);
            players[i].piece = pieces[i];
        }
    }

    void checkName(string& fullName, string& firstName, string& lastName)
    {
        firstName = "";
        lastName = "";
        bool foundSpace = false;

        for (int i = 0; i < fullName.length(); i++)
        {
            char c = fullName[i];

            if (c == 32)
            {
                foundSpace = true;
                continue;
            }

            if (!foundSpace)
            {
                firstName += c;
            }
            else
            {
                lastName += c;
            }
        }

        capitalName(firstName);
        capitalName(lastName);
    }

    bool isValidName(const string& name)
    {
        if (name.empty()) return false;

        int spaceCount = 0;
        bool hasNoSpaceBefore = false;
        bool hasNoSpaceAfter = false;

        for (int i = 0; i < name.length(); i++)
        {
            char c = name[i];

            if (!((c >= 65 && c <= 90) || (c >= 97 && c <= 122) || c == 32))
            {
                return false;
            }

            if (c == 32)
            {
                spaceCount++;
                if (i == 0 || i == name.length() - 1)
                {
                    return false;
                }
            }
            else
            {
                if (spaceCount == 0)
                {
                    hasNoSpaceBefore = true;
                }
                else
                {
                    hasNoSpaceAfter = true;
                }
            }
        }

        return spaceCount == 1 && hasNoSpaceBefore && hasNoSpaceAfter;
    }

    void capitalName(string& name)
    {
        if (name.empty()) return;

        if (name[0] >= 97 && name[0] <= 122)
        {
            name[0] = name[0] - 32;
        }

        for (int i = 1; i < name.length(); i++)
        {
            if (name[i] >= 65 && name[i] <= 90)
            {
                name[i] = name[i] + 32;
            }
        }
    }

    void setupBoard()
    {
        cout << "Please enter the dimension of the board.\n";

        cout << "Enter the number of rows -> ";
        cin >> numRows;
        while (cin.fail() || numRows < 4 || numRows > 10)
        {
            cout << "Invalid number of rows. Please enter between 4 and 10: ";
            cin.clear();
            cin.ignore(10000, '\n');
            cin >> numRows;
        }

        cout << "Enter the number of columns -> ";
        cin >> numCols;
        while (cin.fail() || numCols < 4 || numCols > 15)
        {
            cout << "Invalid number of columns. Please enter between 4 and 15: ";
            cin.clear();
            cin.ignore(10000, '\n');
            cin >> numCols;
        }

        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                board[row][col] = ' ';
            }
        }
    }

    void setStartingPlayer()
    {
        currentPlayerIndex = 0;
        previousGameStarter = 0;
        totalGames++;
        gameWon = false;
        gameDraw = false;
        movesCount = 0;
    }

    void displayBoard()
    {
        cout << "\nCurrent Board:\n";

        cout << "    ";
        for (int col = 1; col <= numCols; col++)
        {
            cout << setw(3) << col;
        }
        cout << "\n";

        for (int row = 0; row < numRows; row++)
        {
            cout << " " << char('A' + row) << " ";
            for (int col = 0; col < numCols; col++)
            {
                cout << "|" << setw(2) << board[row][col];
            }
            cout << "|\n";
        }

        cout << "    ";
        for (int col = 1; col <= numCols; col++)
        {
            cout << setw(3) << col;
        }
        cout << "\n\n";
    }

    void getPlayerMove()
    {
        Player& currentPlayer = players[currentPlayerIndex];
        string move;

        cout << currentPlayer.firstName << "'s turn (" << currentPlayer.piece << "): ";
        cin >> move;

        while (!isValidMove(move))
        {
            cout << "Invalid move. Please enter move as row letter followed by column number (e.g., A1, b5): ";
            cin >> move;
        }

        int row = move[0] - (move[0] >= 97 ? 97 : 65);

        int col = 0;
        for (int i = 1; i < move.length(); i++)
        {
            char c = move[i];
            if (c < '0' || c > '9')
            {
                return;
            }
            col = col * 10 + (c - '0');
        }
        col = col - 1;

        if (board[row][col] != ' ')
        {
            cout << "That position is already taken. Please choose another: ";
            getPlayerMove();
            return;
        }

        board[row][col] = currentPlayer.piece;
        movesCount++;

        checkGameStatus();

        if (!gameWon && !gameDraw)
        {
            currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers;
        }
    }

    bool isValidMove(const string& move)
    {
        if (move.length() < 2 || move.length() > 3) return false;

        char rowChar = move[0];
        if (!((rowChar >= 65 && rowChar <= 74) || (rowChar >= 97 && rowChar <= 106)))
        {
            return false;
        }

        int rowIndex = rowChar - (rowChar >= 97 ? 97 : 65);
        if (rowIndex >= numRows) return false;

        int col = 0;
        for (int i = 1; i < move.length(); i++)
        {
            char c = move[i];
            if (c < '0' || c > '9')
            {
                return false;
            }
            col = col * 10 + (c - '0');
        }

        if (col < 1 || col > numCols) return false;

        return true;
    }

    void checkGameStatus()
    {
        gameWon = checkWin();

        if (gameWon)
        {
            markAllWinningPieces();
            players[currentPlayerIndex].wins++;

            for (int i = 0; i < numPlayers; i++)
            {
                if (i != currentPlayerIndex)
                {
                    players[i].losses++;
                }
            }
        }
        else if (movesCount == numRows * numCols)
        {
            gameDraw = true;
            for (int i = 0; i < numPlayers; i++)
            {
                players[i].draws++;
            }
        }
    }

    bool checkWin()
    {
        char currentPiece = players[currentPlayerIndex].piece;

        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                if (hasWin(row, col, currentPiece))
                {
                    return true;
                }
            }
        }

        return false;
    }

    bool hasWin(int row, int col, char piece)
    {
        if (col <= numCols - 3 &&
            board[row][col] == piece &&
            board[row][col+1] == piece &&
            board[row][col+2] == piece)
        {
            return true;
        }

        if (row <= numRows - 3 &&
            board[row][col] == piece &&
            board[row+1][col] == piece &&
            board[row+2][col] == piece)
        {
            return true;
        }

        if (row <= numRows - 3 && col <= numCols - 3 &&
            board[row][col] == piece &&
            board[row+1][col+1] == piece &&
            board[row+2][col+2] == piece)
        {
            return true;
        }

        if (row <= numRows - 3 && col >= 2 &&
            board[row][col] == piece &&
            board[row+1][col-1] == piece &&
            board[row+2][col-2] == piece)
        {
            return true;
        }

        return false;
    }

    void markAllWinningPieces()
    {
        char currentPiece = players[currentPlayerIndex].piece;
        char upperPiece = currentPiece - 32;

        bool capital[10][15] = {false};

        markCompletedWins(currentPiece, upperPiece, capital);
        markGapPatterns(currentPiece, upperPiece, capital);

        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                if (capital[row][col])
                {
                    board[row][col] = upperPiece;
                }
            }
        }
    }

    void displayStatistics()
    {
        cout << "\n==================================================\n";
        cout << "Total game played = " << totalGames << "\n";
        cout << "==================================================\n";

        cout << setw(20) << right << " " << " | "
             << setw(4) << "WIN" << " | "
             << setw(4) << "LOSS" << " | "
             << setw(4) << "DRAW" << "\n";
        cout << "--------------------------------------------------\n";

        for (int i = 0; i < numPlayers; i++)
        {
            string fullName = players[i].firstName + " " + players[i].lastName;
            cout << setw(20) << right << fullName << " | "
                 << setw(4) << players[i].wins << " | "
                 << setw(4) << players[i].losses << " | "
                 << setw(4) << players[i].draws << "\n";
        }
        cout << "==================================================\n\n";
    }

    bool askToContinue()
    {
        char choice;
        cout << "Play another game? (y/n): ";
        cin >> choice;

        while (cin.fail() || (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N'))
        {
            cout << "Please enter 'y' to continue or 'n' to quit: ";
            cin.clear();
            cin.ignore(10000, '\n');
            cin >> choice;
        }

        return choice == 'y' || choice == 'Y';
    }

    void resetBoard()
    {
        // Store who started the previous game
        previousGameStarter = currentPlayerIndex;

        // Reset the board
        for (int row = 0; row < numRows; row++)
        {
            for (int col = 0; col < numCols; col++)
            {
                board[row][col] = ' ';
            }
        }

        gameWon = false;
        gameDraw = false;
        movesCount = 0;
        totalGames++;

        if (isGameWon())
        {
            currentPlayerIndex = (previousGameStarter + 1) % numPlayers;
        }
        else if (isGameDraw())
        {
            currentPlayerIndex = (previousGameStarter + 1) % numPlayers;
        }
    }

    bool isGameWon()
    {
        return gameWon;
    }

    bool isGameDraw()
    {
        return gameDraw;
    }

    string getWinnerName()
    {
        return players[currentPlayerIndex].firstName + " " + players[currentPlayerIndex].lastName;
    }
};

int main()
{
    TicTacToe game;

    game.setupPlayers();
    game.setupBoard();
    game.setStartingPlayer();

    bool quit = true;

    while (quit)
    {
        while (!game.isGameWon() && !game.isGameDraw())
        {
            game.displayBoard();
            game.getPlayerMove();
        }

        game.displayBoard();

        if (game.isGameWon())
        {
            cout << "Game Over! " << game.getWinnerName() << " wins!\n";
        }
        else
        {
            cout << "Game Over! It's a draw!\n";
        }

        game.displayStatistics();

        quit = game.askToContinue();

        if (quit)
        {
            game.setupBoard();
            game.resetBoard();
        }
    }

}