#ifndef MATCH
#define MATCH_H
using namespace std;

class Match
{
//ATTRIBUTES
public:
    string player1;
    string player2;
    string type;
    string victory;
    string score;
//CONSTRUCTORS
    Match(string player1, string player2, string type, string victory, string score)
    {
        this->player1 = player1;
        this->player2 = player2;
        this->type = type;
        this->victory = victory;
        this->score = score;
    }
//METHODS
    void display();
};

void Match::display()
{
    cout << victory << " against " << player2 << " in " << type << " game scoring " << score << endl;
    
}

#endif