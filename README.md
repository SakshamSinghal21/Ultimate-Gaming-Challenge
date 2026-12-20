# Ultimate Gaming Challenge (C++)

A multi-level console game made in C++. It uses Breadth-First Search (BFS) to solve shortest
path problems (Knight's minimum moves and Snakes & Ladders), and has an interactive
Mastermind code-breaking game as the last level.

## Levels

1. **Knight's Minimum Moves** - a knight and a target are placed on a chessboard. Guess the
   fewest moves needed. The answer comes from BFS, and the game shows the route.
2. **Snakes & Ladders** - a random board with ladders and snakes. Guess the fewest dice
   throws needed to reach square 100 (BFS again).
3. **Mastermind** - crack a secret 4 digit code in 10 tries using the exact / partial hints.

Play the campaign to go through all three levels for a score out of 100, or pick a single level.

## What is used

- **BFS** for the shortest path problems (levels 1 and 2).
- **STL data structures**
  - `queue` - the BFS queue
  - `map` - parent squares to rebuild the route, the ladder/snake positions, digit counts in
    Mastermind, and the scores for each level
  - `vector` - the board grid, distances, the secret code and guesses
- **State transitions** - `main.cpp` keeps the game in a state (menu, level 1, level 2,
  level 3, result) and moves from one state to the next.
- **Modular programming** - every level has its own .h and .cpp file, and input handling is
  in `input.cpp`.

## Files

```
main.cpp        menu, game states, final score
knight.cpp/.h   level 1
snakes.cpp/.h   level 2
mastermind.cpp/.h   level 3
input.cpp/.h    safe input reading
Makefile
```

## Build and run

```
make
./game
```

You can also give a number to get the same puzzles every time: `./game 42`

## How the BFS works

Every square is a node and every move is an edge that costs 1 step, so the first time BFS
reaches a square is the shortest way to get there. For the knight the edges are the 8 knight
moves. For Snakes & Ladders the edges are the dice rolls 1-6, and if you land on a ladder or a
snake you are sent to the other end. Exact roll is needed to finish on square 100.

## Mastermind scoring of guesses

Exact matches are counted first. The remaining digits of the code are counted in a `map`, and
each one can only be matched once, so repeated digits are handled correctly
(code 1122 and guess 1111 gives 2 exact, 0 partial).
