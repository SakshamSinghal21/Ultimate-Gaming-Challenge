#include "snakes.h"
#include "input.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <algorithm>
#include <cstdlib>
using namespace std;

// Every square is a node and every dice roll (1 to 6) is an edge.
// If the square we land on has a ladder or snake we get moved to its other end.
// BFS gives the fewest throws. We need the exact number to finish on the last square.
int minThrows(map<int, int>& jumps, int size, vector<int>& rolls, vector<int>& squares) {
    vector<int> dist(size + 1, -1);
    vector<int> parent(size + 1, 0);
    vector<int> dice(size + 1, 0);
    queue<int> q;

    dist[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        if (cur == size) break;

        for (int d = 1; d <= 6; d++) {
            int next = cur + d;
            if (next > size) continue;
            if (jumps.count(next)) next = jumps[next];
            if (dist[next] != -1) continue;
            dist[next] = dist[cur] + 1;
            parent[next] = cur;
            dice[next] = d;
            q.push(next);
        }
    }

    rolls.clear();
    squares.clear();
    if (dist[size] == -1) return -1;

    int s = size;
    while (s != 1) {
        squares.push_back(s);
        rolls.push_back(dice[s]);
        s = parent[s];
    }
    reverse(squares.begin(), squares.end());
    reverse(rolls.begin(), rolls.end());
    return dist[size];
}

// random board with 8 ladders and 7 snakes, tries again if 100 can't be reached
map<int, int> makeBoard() {
    while (true) {
        map<int, int> jumps;
        vector<bool> used(101, false);
        used[1] = true;
        used[100] = true;

        int count = 0;
        while (count < 8) {                       // ladders
            int bottom = 2 + rand() % 78;         // 2..79
            int top = bottom + 8 + rand() % (99 - bottom - 8 + 1);
            if (used[bottom] || used[top]) continue;
            used[bottom] = true;
            used[top] = true;
            jumps[bottom] = top;
            count++;
        }

        count = 0;
        while (count < 7) {                       // snakes
            int head = 10 + rand() % 90;          // 10..99
            int tail = 2 + rand() % (head - 8 - 2 + 1);
            if (used[head] || used[tail]) continue;
            used[head] = true;
            used[tail] = true;
            jumps[head] = tail;
            count++;
        }

        vector<int> r, s;
        if (minThrows(jumps, 100, r, s) != -1) return jumps;
    }
}

void showBoard(map<int, int>& jumps) {
    cout << "\n  ^ = ladder starts here, v = snake head\n\n";
    for (int row = 9; row >= 0; row--) {
        cout << "  ";
        for (int i = 0; i < 10; i++) {
            int col = (row % 2 == 0) ? i : 9 - i;   // rows go left-right, then right-left
            int sq = row * 10 + col + 1;
            char mark = ' ';
            if (jumps.count(sq)) mark = (jumps[sq] > sq) ? '^' : 'v';
            cout << setw(3) << sq << mark << " ";
        }
        cout << "\n";
    }

    cout << "\n  Ladders: ";
    for (auto it = jumps.begin(); it != jumps.end(); ++it)
        if (it->second > it->first) cout << it->first << "->" << it->second << "  ";
    cout << "\n  Snakes:  ";
    for (auto it = jumps.begin(); it != jumps.end(); ++it)
        if (it->second < it->first) cout << it->first << "->" << it->second << "  ";
    cout << "\n\n";
}

int playSnakes() {
    cout << "\n===== LEVEL 2: SNAKES & LADDERS =====\n";
    cout << "Start on square 1 and land exactly on 100.\n";
    cout << "What is the minimum number of dice throws needed to win?\n";
    cout << "Exact = 30 points, off by 1 = 20, off by 2 = 10.\n";

    map<int, int> jumps = makeBoard();
    vector<int> rolls, squares;
    int best = minThrows(jumps, 100, rolls, squares);

    showBoard(jumps);

    int guess = getInt("Your answer: ", 1, 60);
    int diff = abs(guess - best);
    int pts = 0;
    if (diff == 0) pts = 30;
    else if (diff == 1) pts = 20;
    else if (diff == 2) pts = 10;

    if (diff == 0) cout << "Perfect! +" << pts << "\n";
    else cout << "Minimum is " << best << " throws. +" << pts << "\n";

    cout << "\nBest way to play it:\n";
    int pos = 1;
    for (int i = 0; i < best; i++) {
        int landed = pos + rolls[i];
        cout << "  throw " << i + 1 << ": roll " << rolls[i] << ", " << pos << " -> " << landed;
        if (squares[i] > landed) cout << " (ladder) -> " << squares[i];
        if (squares[i] < landed) cout << " (snake) -> " << squares[i];
        cout << "\n";
        pos = squares[i];
    }

    cout << "\nLevel 2 score: " << pts << "/30\n";
    return pts;
}
