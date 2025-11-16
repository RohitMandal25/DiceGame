#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Player {
    string name;
    int wins;
public:
    Player(string name) {
        this->name = name;
        this->wins = 0;
    }

    string getName() {
        return this->name;
    }

    int getWins() {
        return this->wins;
    }

    void incrementWins() {
        this->wins++;
    }
};

class Dice {
public:
    int roll() {
        int v = (rand() % 6) + 1;
        return v;
    }
};

class DiceGame {
    vector<Player> list;
public:
    DiceGame() {
        cout << "How many players are there ?" << endl;
        int n;
        cin >> n;
        for (int i = 0; i < n; i++) {
            string name;
            cout << "Please tell the name of the player" << (i + 1) << endl;
            cin >> name;
            Player p(name);
            list.push_back(p);
        }
    }

    void playGame() {
        Dice d;
        int highestVal = 0;
        int indOfPlayer = -1;
        for (int i = 0; i < list.size(); i++) {
            int op = d.roll();
            cout << list[i].getName() << " rolled a " << op << endl;
            if (op > highestVal) {
                highestVal = op;
                indOfPlayer = i;
            } else if (op == highestVal) {
                indOfPlayer = -1; // No winner in case of a tie
            }
        }

        if (indOfPlayer != -1) {
            cout << list[indOfPlayer].getName() << " wins this round!" << endl;
            list[indOfPlayer].incrementWins();
        } else {
            cout << "It's a tie! No one wins this round." << endl;
        }
    }

    void showGameResult() {
        if (list.size() == 0) {
            cout << "Hey no result before playing atleast 1 round" << endl;
            return;
        }
        for (int i = 0; i < list.size(); i++) {
            cout << "player" << (i + 1) << " " << list[i].getName() << " score is " << list[i].getWins() << endl;
        }
    }
};

int main() {
    srand(time(0));
    cout << "Hey Welcome to the Dice console game!!" << endl;

    DiceGame dc;
    while (1) {
        cout << "*** Game Menu ***" << endl;
        cout << "1. Start the Game" << endl;
        cout << "2. Show the results" << endl;
        cout << "3. Exit" << endl;
        int ch;
        cin >> ch;

        switch (ch) {
        case 1:
            dc.playGame();
            break;
        case 2:
            dc.showGameResult();
            break;
        case 3:
            return 0;
        default:
            cout << "Not a Valid input!!" << endl;
            break;
        }
    }
    return 0;
}