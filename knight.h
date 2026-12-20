#ifndef KNIGHT_H
#define KNIGHT_H

#include <vector>
#include <utility>

// BFS shortest path for a knight on an 8x8 board. Fills path with the squares visited.
int knightMoves(int sr, int sc, int tr, int tc, std::vector<std::pair<int, int>>& path);

// Level 1, returns the score (max 30)
int playKnight();

#endif
