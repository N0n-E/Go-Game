#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <utility>

// Constants
const int BOARD_SIZE = 19;

// Enumerations
enum Stone { EMPTY = 0, BLACK = 1, WHITE = 2 };

class Board {
public:
    int grid[BOARD_SIZE][BOARD_SIZE];
    int blackCaptures;
    int whiteCaptures;
    
    Board();
    void reset();
    bool isValid(int x, int y);
    bool isEmpty(int x, int y);
    void placeStone(int x, int y, Stone color);
    void removeStone(int x, int y);
    int countLiberties(int x, int y, bool visited[BOARD_SIZE][BOARD_SIZE]);
    std::vector<std::pair<int, int>> captureGroup(int x, int y);
    void captureGroupHelper(int x, int y, Stone color, std::vector<std::pair<int, int>>& captured);
    std::vector<std::pair<int, int>> checkCapturesOptimized(int lastX, int lastY, Stone oppositeColor);
    int calculateScore(Stone color);
    bool belongsToTerritory(int x, int y, Stone color, bool visited[BOARD_SIZE][BOARD_SIZE]);
};

#endif // BOARD_H