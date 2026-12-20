#ifndef SNAKES_H
#define SNAKES_H

#include <map>
#include <vector>

// BFS minimum dice throws from square 1 to square 'size' (-1 if it can't be reached).
// jumps maps a square to where the ladder/snake takes you.
int minThrows(std::map<int, int>& jumps, int size, std::vector<int>& rolls, std::vector<int>& squares);

// Level 2, returns the score (max 30)
int playSnakes();

#endif
