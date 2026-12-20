CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
OBJS = main.cpp input.cpp knight.cpp snakes.cpp mastermind.cpp

game: $(OBJS) input.h knight.h snakes.h mastermind.h
	$(CXX) $(CXXFLAGS) $(OBJS) -o game

clean:
	rm -f game
