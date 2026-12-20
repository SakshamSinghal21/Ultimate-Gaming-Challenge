#include "input.h"
#include <iostream>
#include <cstdlib>
#include <cctype>
using namespace std;

// reads one full line, exits if input ends (ctrl+d)
string getLine(string msg) {
    cout << msg;
    string line;
    if (!getline(cin, line)) {
        cout << "\nBye!\n";
        exit(0);
    }
    while (!line.empty() && (line.back() == ' ' || line.back() == '\r'))
        line.pop_back();
    while (!line.empty() && line[0] == ' ')
        line.erase(0, 1);
    return line;
}

// keeps asking until the user types a number between lo and hi
int getInt(string msg, int lo, int hi) {
    while (true) {
        string s = getLine(msg);
        bool ok = !s.empty() && s.size() < 6;
        for (char c : s)
            if (!isdigit(c)) ok = false;
        if (ok) {
            int v = stoi(s);
            if (v >= lo && v <= hi) return v;
        }
        cout << "Please enter a number between " << lo << " and " << hi << "\n";
    }
}
