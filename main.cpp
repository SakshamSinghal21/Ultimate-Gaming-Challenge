#include <iostream>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
#include "input.h"
#include "knight.h"
#include "snakes.h"
#include "mastermind.h"
using namespace std;

// the game is always in one of these states, and each state moves to the next one
enum State { MENU, LEVEL1, LEVEL2, LEVEL3, RESULT, QUIT };

void howToPlay() {
    cout << "\n===== HOW TO PLAY =====\n";
    cout << "Level 1  Knight's Moves    - find the fewest knight moves between two squares\n";
    cout << "Level 2  Snakes & Ladders  - find the fewest dice throws to reach square 100\n";
    cout << "Level 3  Mastermind        - crack the secret 4 digit code\n\n";
    cout << "In levels 1 and 2 the answer is worked out with BFS, so it is always the true minimum.\n";
    cout << "Play the campaign to go through all three levels for a score out of 100.\n";
}

string getRank(int score) {
    if (score >= 80) return "Grandmaster";
    if (score >= 60) return "Strategist";
    if (score >= 40) return "Apprentice";
    return "Rookie";
}

int main(int argc, char* argv[]) {
    if (argc > 1) srand(atoi(argv[1]));   // optional seed, same puzzles every time
    else srand(time(0));

    map<string, int> scores;   // level name -> score
    bool campaign = false;     // true while playing all the levels in a row
    State state = MENU;

    cout << "=====================================\n";
    cout << "     ULTIMATE GAMING CHALLENGE\n";
    cout << "=====================================\n";

    while (state != QUIT) {
        switch (state) {
            case MENU: {
                cout << "\n1. Campaign (all 3 levels)\n";
                cout << "2. Level 1 - Knight's Minimum Moves\n";
                cout << "3. Level 2 - Snakes & Ladders\n";
                cout << "4. Level 3 - Mastermind\n";
                cout << "5. How to play\n";
                cout << "0. Exit\n\n";
                int choice = getInt("Choose: ", 0, 5);
                campaign = false;
                scores.clear();
                if (choice == 1) { campaign = true; state = LEVEL1; }
                else if (choice == 2) state = LEVEL1;
                else if (choice == 3) state = LEVEL2;
                else if (choice == 4) state = LEVEL3;
                else if (choice == 5) howToPlay();
                else state = QUIT;
                break;
            }
            case LEVEL1:
                scores["Knight"] = playKnight();
                state = campaign ? LEVEL2 : MENU;
                break;
            case LEVEL2:
                scores["Snakes"] = playSnakes();
                state = campaign ? LEVEL3 : MENU;
                break;
            case LEVEL3:
                scores["Mastermind"] = playMastermind();
                state = campaign ? RESULT : MENU;
                break;
            case RESULT: {
                int total = 0;
                cout << "\n===== CAMPAIGN COMPLETE =====\n";
                for (auto it = scores.begin(); it != scores.end(); ++it) {
                    cout << it->first << ": " << it->second << "\n";
                    total += it->second;
                }
                cout << "Total: " << total << "/100   Rank: " << getRank(total) << "\n";
                state = MENU;
                break;
            }
            default:
                break;
        }
    }

    cout << "Thanks for playing!\n";
    return 0;
}
