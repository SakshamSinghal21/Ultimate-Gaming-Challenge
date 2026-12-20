#ifndef MASTERMIND_H
#define MASTERMIND_H

#include <vector>

// exact = right digit right place, partial = right digit wrong place
void checkGuess(std::vector<int>& code, std::vector<int>& guess, int& exact, int& partial);

// Level 3, returns the score (max 40)
int playMastermind();

#endif
