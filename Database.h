#ifndef DATABASE
#define DATABASE_H
#include <iostream>
#include <fstream>
#include <vector>
class Match;
using namespace std;
class Database
{
public:
    void writeUser(string,string);  
    bool login(string, string);
    bool checkUsername(string);
    bool checkPassword(string);
    vector<Match> loadHistory(string);
    void addMatch(Match);
    
};

vector<string> split(string line)
{
  vector<string> split_line;
  string word = "";
  for(int i = 0; i < line.length(); i++)
  {
    if(line[i] == ',')
    {
      split_line.push_back("0");
      continue;
    }
    word += line[i];
    if(i == line.length() - 1)
      split_line.push_back(word);
    
    if(line[i+1] == ',')
    {
      split_line.push_back(word);
      word = "";
      i++;
    }
    
  }
  return split_line;
}

bool Database::login(string username,string password)
{
    string line;
    vector<string> logs;
    ifstream infile ("Logs.txt");
    if (infile.is_open())
    {
        while ( getline (infile,line) )
        {
            logs = split(line);
            if(logs[0] == username && logs[1] == password) 
            {
                infile.close();
                return true;
            }
        }
        infile.close();
    }
    return false;
}

bool Database::checkUsername(string username)
{
    string line;
    vector<string> logs;
    ifstream infile ("Logs.txt");
    if (infile.is_open())
    {
        while ( getline (infile,line) )
        {
            logs = split(line);
            if(logs[0] == username) 
            {
                infile.close();
                return true;
            }
        }
        infile.close();
    }
    return false;
}

bool Database::checkPassword(string password)
{
    string line;
    vector<string> logs;
    ifstream infile ("Logs.txt");
    if (infile.is_open())
    {
        while ( getline (infile,line) )
        {
            logs = split(line);
            if(logs[1] == password) 
            {
                infile.close();
                return true;
            }
        }
        infile.close();
    }
    return false;
}
vector<Match> Database::loadHistory(string username)
{
    string line;
    vector<string> logs;
    vector<Match> history;
    ifstream infile ("Matches.txt");
    if (infile.is_open())
    {
        while ( getline (infile,line) )
        {
            logs = split(line);
            if(logs[0] == username) 
            {
                Match loadingMatch(logs[0],logs[1],logs[2],logs[3],logs[4]);
                history.push_back(loadingMatch);
            }
        }
        infile.close();
    }
    return history;
}
void Database::addMatch(Match match)
{
    ofstream outfile;
    outfile.open ("Matches.txt", ios::app);
    if(outfile.is_open())
    {
        outfile << "\n" << match.player1 << "," << match.player2 << "," << match.victory << "," << match.score;
        outfile.close();
    }
}

void Database::writeUser(string username, string password)
{
    ofstream outfile;
    outfile.open ("Logs.txt", ios::app);
    if(outfile.is_open())
    {
        outfile << "\n" <<username << "," << password;
        outfile.close();
    }
}
#endif