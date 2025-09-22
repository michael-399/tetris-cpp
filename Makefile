CXX = g++
CXXFLAGS = -Wall -std=c++17
SRC = src/tetris.cpp tools/test.cpp
INCLUDE = -Iinclude

all: tetris

tetris: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(INCLUDE) -o tetris

clean:
	rm -f tetris
