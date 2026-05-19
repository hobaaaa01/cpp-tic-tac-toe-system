#ifndef PLAYER
#define PLAYER_H
#include <vector>
class Match;
using namespace std;


class Player
{
//ATTRIBUTES
public:
    string username;
    string password;
    vector<Match> matchHistory;
    
//CONSTRUCTORS
    Player()
    {
        username = "GUEST";
        password = "";
    }
    Player(string username, string password)
    {
        this->username = username;
        this->password = password;
    }

//METHODS
    void displayName();
    void displayMatchHistory();

    
};

void Player::displayName()
{
    cout << username << " is logged in..." << endl;
}
void Player::displayMatchHistory()
{
    for(int i = 0; i<matchHistory.size(); i++)
    {
        matchHistory[i].display();
    }
}
#endif

