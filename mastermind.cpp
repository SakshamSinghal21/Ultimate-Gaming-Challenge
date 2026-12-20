#include "mastermind.h"
#include "input.h"
#include <iostream>
#include <map>
#include <string>
#include <cstdlib>
using namespace std;

const int LEN = 4;
const int COLORS = 6;
const int MAX_TRIES = 10;

void checkGuess(vector<int>& code, vector<int>& guess, int& exact, int& partial) {
    exact = 0;
    partial = 0;

    // count the digits of the code that were not matched exactly
    map<int, int> left;
    for (int i = 0; i < (int)code.size(); i++) {
        if (code[i] == guess[i]) exact++;
        else left[code[i]]++;
    }

    // each leftover digit can only be used once, so repeated digits work properly
    for (int i = 0; i < (int)code.size(); i++) {
        if (code[i] == guess[i]) continue;
        if (left[guess[i]] > 0) {
            partial++;
            left[guess[i]]--;
        }
    }
}

// turns "1 2 3 4" or "1234" into a vector, returns false if it isn't valid
bool readGuess(string s, vector<int>& guess) {
    guess.clear();
    for (char c : s) {
        if (c == ' ') continue;
        if (c < '1' || c > '0' + COLORS) return false;
        guess.push_back(c - '0');
    }
    return (int)guess.size() == LEN;
}

string codeToString(vector<int>& code) {
    string s = "";
    for (int d : code) s += to_string(d);
    return s;
}

int playMastermind() {
    cout << "\n===== LEVEL 3: MASTERMIND =====\n";
    cout << "I picked a secret code with " << LEN << " digits, each from 1 to " << COLORS << ".\n";
    cout << "Digits can repeat. You get " << MAX_TRIES << " tries.\n";
    cout << "After each guess you see:\n";
    cout << "  exact   = right digit in the right place\n";
    cout << "  partial = right digit in the wrong place\n";
    cout << "Type 'hint' to reveal one digit (uses up a try) or 'quit' to give up.\n";
    cout << "Score: 40 if you get it on try 1, minus 4 for every extra try.\n";

    vector<int> code;
    for (int i = 0; i < LEN; i++) code.push_back(1 + rand() % COLORS);

    vector<bool> shown(LEN, false);
    vector<string> history;

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        bool done = false;
        while (!done) {
            string input = getLine("\nTry " + to_string(attempt) + "/" + to_string(MAX_TRIES) + ": ");

            if (input == "quit") {
                cout << "The code was " << codeToString(code) << ". +0\n";
                return 0;
            }

            if (input == "hint") {
                vector<int> hidden;
                for (int i = 0; i < LEN; i++)
                    if (!shown[i]) hidden.push_back(i);
                if (hidden.empty()) {
                    cout << "Everything is already revealed.\n";
                    continue;
                }
                int pos = hidden[rand() % hidden.size()];
                shown[pos] = true;
                cout << "Hint: digit " << pos + 1 << " is " << code[pos] << "\n";
                history.push_back("(hint)");
                done = true;
                continue;
            }

            vector<int> guess;
            if (!readGuess(input, guess)) {
                cout << "Type " << LEN << " digits, each between 1 and " << COLORS << ".\n";
                continue;
            }

            int exact, partial;
            checkGuess(code, guess, exact, partial);
            string line = codeToString(guess) + " -> " + to_string(exact) + " exact, " +
                          to_string(partial) + " partial";
            history.push_back(line);
            cout << line << "\n";

            if (exact == LEN) {
                int pts = 40 - 4 * (attempt - 1);
                cout << "\nYou cracked it on try " << attempt << "! +" << pts << "\n";
                cout << "\nLevel 3 score: " << pts << "/40\n";
                return pts;
            }
            done = true;
        }
    }

    cout << "\nOut of tries. The code was " << codeToString(code) << ".\n";
    cout << "Your guesses:\n";
    for (int i = 0; i < (int)history.size(); i++)
        cout << "  " << i + 1 << ". " << history[i] << "\n";
    cout << "\nLevel 3 score: 0/40\n";
    return 0;
}
