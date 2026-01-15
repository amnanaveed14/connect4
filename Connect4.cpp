#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
#include <fstream>
using namespace std;

// Global variables for the board size (rows and columns)
const int ROWS = 6;
const int COLS = 7;
// 2D Array for the game board
char board[ROWS][COLS];

// ANSI code for colors
const string RESET = "\033[0m";
const string RED = "\033[31m";     
const string YELLOW = "\033[33m";  
const string BLUE = "\033[34m";    
const string CYAN = "\033[36m";    
const string GREEN = "\033[32m";   

// Function to make sure the user enters a number and not a character
// If they enter a character, the program will ask again and not crash
int getValidIntInput() {
    int value;
    while (true) {
        if (cin >> value) {
            // clear the buffer manually
            cin.ignore(10000, '\n'); 
            return value;
        } else {
            cout << RED << "Invalid input! Please enter a number: " << RESET;
            cin.clear(); // clear error flag
            cin.ignore(10000, '\n'); // clear the bad input
        }
    }
}

// Function to check if the name has only alphabets
// Using a loop to check every character of the string manually
string getValidName(string prompt) {
    string name;
    while (true) {
        cout << prompt;
        cin >> name;

        // Clear buffer manually
        cin.ignore(10000, '\n');

        bool valid = true;
        // loop through the string length
        for (int i = 0; i < name.length(); i++) {
            char c = name[i];
            
            // Checking ASCII ranges for Uppercase (A-Z) and Lowercase (a-z)
            // If the character is not between A-Z and not between a-z, it is invalid
            bool isBigLetter = (c >= 'A' && c <= 'Z');
            bool isSmallLetter = (c >= 'a' && c <= 'z');

            if (!isBigLetter && !isSmallLetter) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return name;
        } else {
            cout << RED << "Invalid name! Use alphabets only (No numbers/symbols)." << RESET << endl;
        }
    }
}

void initializeBoard() {
    // using nested for loops for 2D array
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the board on the screen
void displayBoard() {
    // system cls clears the screen so the board stays in one place
    system("cls"); 
    
    cout << "\n" << BLUE << "  CONNECT 4 GAME  " << RESET << "\n";
    cout << " 0   1   2   3   4   5   6\n"; 
    cout << BLUE << "-----------------------------" << RESET << endl;

    // loop to print rows
    for (int i = 0; i < ROWS; ++i) {
        cout << BLUE << "|" << RESET;
        // loop to print columns
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == 'X')
                cout << " " << RED << "O" << RESET << " " << BLUE << "|" << RESET; 
            else if (board[i][j] == 'O')
                cout << " " << YELLOW << "O" << RESET << " " << BLUE << "|" << RESET; 
            else
                cout << "   " << BLUE << "|" << RESET;
        }
        cout << endl;
        cout << BLUE << "-----------------------------" << RESET << endl;
    }
    cout << endl;
}

// Function to check if the user selected a valid column
bool isValidMove(int col) {
    // column must be between 0 and 6, and the top spot must be empty
    return (col >= 0 && col < COLS && board[0][col] == ' ');
}

// Function to put the player's piece in the board
void makeMove(int col, char player) {
    // start from the bottom row and go up
    for (int i = ROWS - 1; i >= 0; --i) {
        if (board[i][col] == ' ') {
            board[i][col] = player;
            break; // break the loop once find an empty spot
        }
    }
}

// Function to check if a player has won
bool checkWinner(char player) {
    // Check horizontal lines
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS - 3; ++j) {
            if (board[i][j] == player && board[i][j + 1] == player && 
                board[i][j + 2] == player && board[i][j + 3] == player)
                return true;
        }
    }
    // Check vertical lines
    for (int i = 0; i < ROWS - 3; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == player && board[i + 1][j] == player && 
                board[i + 2][j] == player && board[i + 3][j] == player)
                return true;
        }
    }
    // Check diagonal lines (down-right)
    for (int i = 0; i < ROWS - 3; ++i) {
        for (int j = 0; j < COLS - 3; ++j) {
            if (board[i][j] == player && board[i + 1][j + 1] == player && 
                board[i + 2][j + 2] == player && board[i + 3][j + 3] == player)
                return true;
        }
    }
    // Check diagonal lines (up-right)
    for (int i = 3; i < ROWS; ++i) {
        for (int j = 0; j < COLS - 3; ++j) {
            if (board[i][j] == player && board[i - 1][j + 1] == player && 
                board[i - 2][j + 2] == player && board[i - 3][j + 3] == player)
                return true;
        }
    }
    return false;
}

// Function for the toss logic
void toss(string p1Name, string p2Name) {
    int choice;
    cout << CYAN << "\n--- COIN TOSS ---" << RESET << endl;
    cout << p1Name << ", choose " << GREEN << "0" << RESET << " for Heads or " << GREEN << "1" << RESET << " for Tails: ";
    
    // validation loop
    while(true) {
        choice = getValidIntInput();
        if(choice == 0 || choice == 1) break;
        cout << RED << "Invalid choice! Enter 0 or 1: " << RESET;
    }

    // using random function for toss
    srand(time(0));
    int result = rand() % 2;

    cout << "Coin outcome: " << (result == 0 ? "Heads (0)" : "Tails (1)") << endl;

    // using if-else to decide winner
    if (choice == result) {
        cout << GREEN << p1Name << " wins the toss!" << RESET << endl;
    } else {
        cout << GREEN << p2Name << " wins the toss!" << RESET << endl;
    }
    cout << "Press Enter to start the game...";
    cin.ignore(10000, '\n'); 
    cin.get();
}

// File handling function to save who won
void updateWinningDetails(const string& player1, const string& player2, char winner) {
    // opening file in append mode so previous data is not lost
    ofstream file("winning_details.txt", ios::app);
    if (file.is_open()) {
        string winnerName = (winner == 'X') ? player1 : player2;
        file << "Match: " << player1 << " vs " << player2 << " | Winner: " << winnerName << endl;
        file.close();
        cout << GREEN << "Game saved to record." << RESET << endl;
    } else {
        cout << RED << "Error saving file." << RESET << endl;
    }
}

// File handling function to save every move
void logMove(int column, char player) {
    ofstream file("game_log.txt", ios::app);
    if (file.is_open()) {
        file << "Player " << player << " -> Col " << column << endl;
        file.close();
    }
}

// Function to read data from a file and show on console
void displayFileContent(const string& filename) {
    // using c_str() to convert string 
    ifstream file(filename.c_str());
    if (file.is_open()) {
        string line;
        cout << CYAN << "--- Reading " << filename << " ---" << RESET << endl;
        // loop to read line by line
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    } else {
        cout << RED << "Could not open file." << RESET << endl;
    }
}

// Main function 
int main() {
    // clearing the log file at start
    ofstream clearLog("game_log.txt", ios::trunc);
    clearLog.close();

    string name1, name2;
    char currentPlayer = 'X';

    cout << BLUE << "********************************************" << endl;
    cout << "         WELCOME TO CONNECT 4         " << endl;
    cout << "********************************************" << RESET << endl;
    
    // calling function to get names
    name1 = getValidName("Player 1 (Red), Enter Name: ");
    name2 = getValidName("Player 2 (Yellow), Enter Name: ");

    toss(name1, name2);
    initializeBoard();

    // infinite loop for the game until someone wins
    while (true) {
        displayBoard();

        // Checking whose turn it is
        string currentName = (currentPlayer == 'X') ? name1 : name2;
        string colorCode = (currentPlayer == 'X') ? RED : YELLOW;

        cout << colorCode << currentName << "'s Turn (" << (currentPlayer == 'X' ? "Red" : "Yellow") << ")" << RESET;
        cout << "\nEnter column (0-6): ";
        
        int column = getValidIntInput();

        // Checking if the move is allowed
        if (isValidMove(column)) {
            makeMove(column, currentPlayer);
            logMove(column, currentPlayer);

            // Checking if someone won
            if (checkWinner(currentPlayer)) {
                displayBoard();
                cout << GREEN << "\n***********************************\n";
                cout << "   CONGRATULATIONS " << currentName << " WINS!   \n";
                cout << "***********************************" << RESET << endl;
                
                updateWinningDetails(name1, name2, currentPlayer);

                // Asking user if they want to see history
                cout << "\nView All Winning History? (1=Yes, 0=No): ";
                int choice = getValidIntInput();
                if (choice == 1) displayFileContent("winning_details.txt");

                // Asking user if they want to see logs
                cout << "\nView Move Log for this game? (1=Yes, 0=No): ";
                choice = getValidIntInput();
                if (choice == 1) displayFileContent("game_log.txt");

                break; // breaking the loop to end the game
            }
            
            // Switch Player turn
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        } else {
            cout << RED << "Invalid move! Column full or out of range." << RESET << endl;
            cin.ignore(10000, '\n'); 
            cin.get(); 
        }
    }

    cout << "\nGame Over. ";
    system("pause");
    return 0;
}
