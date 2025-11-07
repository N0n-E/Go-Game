#ifndef AI_H
#define AI_H

#include "Board.h"
#include <vector>
#include <utility>
#include <algorithm>

// Enumerations
enum Difficulty { EASY, MEDIUM, HARD };

// Move structure
struct Move {
    int x, y;
    Stone color;
    std::vector<std::pair<int, int>> capturedStones;
};

class AI {
public:
    Difficulty diff;
    
    AI(Difficulty d);
    Move getMove(Board& board, Stone color);
    
private:
    Move getEasyMove(Board& board, Stone color);
    Move getMediumMove(Board& board, Stone color);
    Move getHardMove(Board& board, Stone color);
    
    int minimax(Board& board, int depth, bool maximizing, Stone aiColor);
    int minimaxAlphaBeta(Board& board, int depth, int alpha, int beta, bool maximizing, Stone aiColor);
    
    int evaluateBoard(Board& board, Stone aiColor);
    int evaluateGroupLiberties(Board& board, Stone color);
    int evaluateCenterControl(Board& board, Stone color);
    int evaluateStrategicPositions(Board& board, Stone color);
    
    std::vector<std::pair<int, int>> getPossibleMoves(Board& board);
    void sortMovesByStrategy(Board& board, std::vector<std::pair<int, int>>& moves);
    int getMoveHeuristic(Board& board, int x, int y);
    Stone getOpponent(Stone color);
};

#endif // AI_H