#include "knight.h"
#include "input.h"
#include <iostream>
#include <queue>
#include <map>
#include <algorithm>
#include <cstdlib>
using namespace std;

const int N = 8;
int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

// (row 0, col 0) -> "a1"
string squareName(pair<int, int> p) {
    string s = "";
    s += (char)('a' + p.second);
    s += to_string(p.first + 1);
    return s;
}

int knightMoves(int sr, int sc, int tr, int tc, vector<pair<int, int>>& path) {
    vector<vector<int>> dist(N, vector<int>(N, -1));
    map<pair<int, int>, pair<int, int>> parent;   // how we reached each square
    queue<pair<int, int>> q;

    dist[sr][sc] = 0;
    q.push({sr, sc});

    while (!q.empty()) {
        pair<int, int> cur = q.front();
        q.pop();
        if (cur.first == tr && cur.second == tc) break;

        for (int i = 0; i < 8; i++) {
            int nr = cur.first + dr[i];
            int nc = cur.second + dc[i];
            if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            if (dist[nr][nc] != -1) continue;   // already visited
            dist[nr][nc] = dist[cur.first][cur.second] + 1;
            parent[{nr, nc}] = cur;
            q.push({nr, nc});
        }
    }

    // walk back from the target to build the path
    path.clear();
    pair<int, int> p = {tr, tc};
    while (!(p.first == sr && p.second == sc)) {
        path.push_back(p);
        p = parent[p];
    }
    path.push_back({sr, sc});
    reverse(path.begin(), path.end());

    return dist[tr][tc];
}

void showBoard(int sr, int sc, int tr, int tc) {
    cout << "\n";
    for (int r = N - 1; r >= 0; r--) {
        cout << "  " << r + 1 << " ";
        for (int c = 0; c < N; c++) {
            if (r == sr && c == sc) cout << "K ";
            else if (r == tr && c == tc) cout << "T ";
            else cout << ". ";
        }
        cout << "\n";
    }
    cout << "    a b c d e f g h\n";
}

int playKnight() {
    cout << "\n===== LEVEL 1: KNIGHT'S MINIMUM MOVES =====\n";
    cout << "Move the knight (K) to the target (T).\n";
    cout << "How many moves does the fastest route take?\n";
    cout << "Exact answer = 10 points, off by one = 5 points. 3 puzzles.\n";

    int total = 0;
    for (int round = 1; round <= 3; round++) {
        int sr, sc, tr, tc, moves;
        vector<pair<int, int>> path;

        // pick random squares, skip the really easy ones
        do {
            sr = rand() % N;
            sc = rand() % N;
            tr = rand() % N;
            tc = rand() % N;
            moves = knightMoves(sr, sc, tr, tc, path);
        } while (moves < 3);

        cout << "\nPuzzle " << round << "/3: " << squareName({sr, sc})
             << " to " << squareName({tr, tc}) << "\n";
        showBoard(sr, sc, tr, tc);

        int guess = getInt("Your answer: ", 0, 30);
        int diff = abs(guess - moves);
        int pts = 0;
        if (diff == 0) pts = 10;
        else if (diff == 1) pts = 5;
        total += pts;

        if (diff == 0) cout << "Correct! +" << pts << "\n";
        else cout << "Minimum is " << moves << " moves. +" << pts << "\n";

        cout << "Route: ";
        for (int i = 0; i < (int)path.size(); i++) {
            cout << squareName(path[i]);
            if (i + 1 < (int)path.size()) cout << " -> ";
        }
        cout << "\n";
    }

    cout << "\nLevel 1 score: " << total << "/30\n";
    return total;
}
