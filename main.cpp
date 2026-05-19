#include <iostream>

#include "Match.h"
#include "Player.h"
#include "Database.h"

#include <sstream>
#include <cstdlib>
#include <fstream>
#include <limits>

void clear() {
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
    #endif
}
void loggedIn(Player currentPlayer);
void startGame(Player player1, string username);
void drawGrid(int option, vector<vector<char>>& grid);

int main()
{   
    //creating guest player
    Database database;
    
    
    bool flag = true;
    bool isValid = true;
    int option;
    
    while(flag)
    {
        clear();
        cout << "1. Continue as guest" << endl;
        cout << "2. Login" << endl;
        cout << "3. Signup" << endl;
        cout << "4. Terminate" << endl;
        
        if(!isValid) std::cout << "Invalid choice. Please enter a number between 1 and 4." << std::endl;
        
        cin >> option;
        
        
        
        switch (option) {
        case 1:{
            clear();
            isValid = true;
            string username = "GUEST";
            string password = "";
            Player guest(username,password);
            loggedIn(guest);
            break;
        }
        case 2:{
            clear();
            isValid = true;
            string username = "";
            string password = "";
            cin.ignore();
            cout << "Enter your username: ";
            getline(cin, username);
            cout << "Enter your password: ";
            getline(cin, password);
            if(database.login(username,password))
            {
                clear();
                Player online(username,password);
                online.matchHistory = database.loadHistory(username);
                loggedIn(online);
            }
            else cout << "username or password is wrong" << endl << "press enter to continue.." << endl;
            cin.ignore();
            cin.get();
            
            break;
        }
        case 3:{
            clear();
            isValid = true;
            string username = "";
            string password = "";
            cin.ignore();
            
            do{
                clear();
                if(database.checkUsername(username))
                {
                    cout << "Username is already taken...." << endl;
                }
                cout << "To sign up, create a username (3-24 characters): ";
                getline(cin, username);
            } while((username.length() >24 || username.length() <3) || database.checkUsername(username));
            
            do{
                clear();
                cout << "create a password for " << username << " (3-24 characters): ";
                getline(cin, password);
            } while(password.length() >24 || password.length() <3);
            database.writeUser(username,password);
            break;
        }
        case 4:
            clear();
            return 0;
        default:
            isValid = false;
            
            continue;
        }
    }
}

void loggedIn(Player currentPlayer)
{
    int option;
    bool flag = true;
    bool isValid = true;
    while(flag){
        clear();
        cout << "LOGIN SUCCESSFUL" << endl;
        currentPlayer.displayName();
        
        cout << "1. Play" << endl;
        cout << "2. Match History" << endl;
        cout << "3. Logout" << endl;
        
        if(!isValid) std::cout << "Invalid choice. Please enter a number between 1 and 4." << std::endl;
        cin >> option;
        
        switch (option) {
            case 1:{
                clear();
                isValid = true;
                string player2;
                if (cin.peek() == '\n') cin.ignore();
                cout << "Enter a name for player 2" << endl;
                getline(cin,player2);
                startGame(currentPlayer, player2);
                break;
            }
            case 2:{
                clear();
                isValid = true;
                currentPlayer.displayMatchHistory();
                cout << "press enter to continue..." << endl;
                cin.ignore();
                cin.get();
                break;
            }
            case 3:
                clear();
                return;
                break;
            default:
                isValid = false;
                break;
        }
    }
}
//FOR SPLITTING STRING (eg.4x4) INTO TWO SEPERATE INTS
vector<int> splitToInt(const string& input) {
    vector<int> result;
    
    size_t pos = input.find('x');
    
    if (pos != string::npos) {
        string firstPart = input.substr(0, pos);
        string secondPart = input.substr(pos + 1);
        
        int num1 = stoi(firstPart);
        int num2 = stoi(secondPart);
        
        result.push_back(num1);
        result.push_back(num2);
    }
    
    return result;
}
bool checkGameStatus(const vector<vector<char>>& grid, bool& draw) {
    int n = grid.size();
    bool isDraw = true;

    // Check rows and columns
    for (int i = 0; i < n; ++i) {
        bool rowWinP1 = true, rowWinP2 = true;
        bool colWinP1 = true, colWinP2 = true;

        for (int j = 0; j < n; ++j) {
            if (grid[i][j] != 'X') rowWinP1 = false;
            if (grid[i][j] != 'O') rowWinP2 = false;
            if (grid[j][i] != 'X') colWinP1 = false;
            if (grid[j][i] != 'O') colWinP2 = false;
            if (grid[i][j] == ' ') isDraw = false;
        }

        if (rowWinP1 || colWinP1 || rowWinP2 || colWinP2) {
            return true;
        }
    }

    // Check diagonals
    bool diag1WinP1 = true, diag1WinP2 = true;
    bool diag2WinP1 = true, diag2WinP2 = true;

    for (int i = 0; i < n; ++i) {
        if (grid[i][i] != 'X') diag1WinP1 = false;
        if (grid[i][i] != 'O') diag1WinP2 = false;
        if (grid[i][n - i - 1] != 'X') diag2WinP1 = false;
        if (grid[i][n - i - 1] != 'O') diag2WinP2 = false;
    }

    if (diag1WinP1 || diag2WinP1 || diag1WinP2 || diag2WinP2) {
        return true;
    }

    if (isDraw) {
        draw = true;
    }

    return false;
}
void clearGrid(vector<vector<char>>& grid) {
    for (auto& row : grid) {
        row.clear();
    }
    grid.clear();
}
void startGame(Player player1, string player2)
{
    Database database;
    int option;
    bool flag = true;
    bool isValid = true;
    bool player1first = true;
    while(flag){
        clear();
        cout << player1.username << " VS " << player2 << endl;
        cout << "What grid would you like to play on?" << endl;
        cout << "1. 3x3" << endl;
        cout << "2. 4x4" << endl;
        if(!isValid) cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
        cin >> option;
        vector<vector<char>> grid;
        switch (option) {
            case 1:
                clear();
                isValid = true;
                cout << "You have chosen 3x3" << endl;
                drawGrid(option, grid);
                break;
            case 2:{
                clear();
                isValid = true;
                cout << "You have chosen 4x4" << endl;
                drawGrid(option, grid);
                break;
            }
            default:
                isValid = false;
                continue;
        }
        bool game = true;
        
        cout <<endl << "You will choose where to play by writing the position" << endl << "for example: 2x3 means second row, third column" << endl;
        
        string currentPlayer;
        if(player1first) currentPlayer = player1.username;
        else currentPlayer = player2;
        int p1score = 0;
        int p2score = 0;
        while(game)
        {
            
            cout << "Turn to: " << currentPlayer << endl;
            cout << "Where would you like to play? (eg. 2x3)" << endl;
            string move;
            vector<int> dimensions;
            do{
                if (cin.peek() == '\n') cin.ignore();
                
                getline(cin, move);
                dimensions = splitToInt(move);
                if(grid[dimensions[0]-1][dimensions[1]-1] != ' ') cout << "invalid input" << endl;
            } while(grid[dimensions[0]-1][dimensions[1]-1] != ' ');
            grid[dimensions[0]-1][dimensions[1]-1] = currentPlayer == player1.username ? 'X' : 'O';
            bool draw = false;
            string answer;
            if(checkGameStatus(grid,draw)){
                cout << currentPlayer << " wins!" << endl;
                currentPlayer == player1.username ? p1score++ : p2score++;
                do{
                    cout << "Woud you like a rematch? (yes/no)" << endl;
                    if (cin.peek() == '\n') cin.ignore();
                    getline(cin, answer);
                }while(answer != "yes" && answer != "no");
                if(answer == "yes")
                {
                    clear();
                    clearGrid(grid);
                    drawGrid(option,grid);
                    currentPlayer = player2;
                    continue;
                }
                Match result(player1.username, player2, option == 1? "3x3" : "4x4", p1score>p2score? "victory":"defeat",to_string(p1score) + "-" + to_string(p2score));
                database.addMatch(result);
                return;
            }
            else if(draw)
            {
                cout << "The game is drawn" << endl;
                do{
                    cout << "Woud you like a rematch? (yes/no)" << endl;
                    if (cin.peek() == '\n') cin.ignore();
                    getline(cin, answer);
                }while(answer != "yes" && answer != "no");
                if(answer == "yes")
                {
                    clear();
                    clearGrid(grid);
                    drawGrid(option,grid);
                    currentPlayer = player2;
                    continue;
                }
                Match result(player1.username, player2, option == 1? "3x3" : "4x4", p1score>p2score? "victory":"defeat",to_string(p1score) + "-" + to_string(p2score));
                database.addMatch(result);
                return;
            }
            drawGrid(option, grid);
            currentPlayer = currentPlayer == player1.username ? player2 : player1.username;
        }
    }
}
void drawGrid(int option,vector<vector<char>>& grid)
{
    clear();
    bool empty = false;
    if(grid.size()==0){
        int size = 3;
        if(option == 1) size = 3;
        else size = 4;
        for(int i = 0; i<size; i++)
        {
            
            vector<char> col;
            for(int j = 0; j<size; j++)
            {
                cout << "[" << " " << "]\t";
                col.push_back(' ');
            }
            cout << endl;
            grid.push_back(col);
        }
    }
    else
    {
        for(int i = 0; i<grid.size(); i++)
        {
            
            for(int j = 0; j<grid.size(); j++)
                cout << "[" << grid[i][j] << "]\t";
            cout << endl;
        }
    }
}
