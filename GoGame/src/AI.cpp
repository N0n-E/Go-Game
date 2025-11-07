#include "AI.h"
#include <cstdlib>
#include <cmath>

AI::AI(Difficulty d) : diff(d) {}

Move AI::getMove(Board& board, Stone color) {
    if (diff == EASY) {
        return getEasyMove(board, color);
    } else if (diff == MEDIUM) {
        return getMediumMove(board, color);
    } else {
        return getHardMove(board, color);
    }
}

Move AI::getEasyMove(Board& board, Stone color) {
    std::vector<std::pair<int, int>> validMoves;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.isEmpty(i, j)) {
                validMoves.push_back({i, j});
            }
        }
    }
    
    if (validMoves.empty()) return {-1, -1, EMPTY};
    
    int idx = rand() % validMoves.size();
    return {validMoves[idx].first, validMoves[idx].second, color};
}

Move AI::getMediumMove(Board& board, Stone color) {
    const int DEPTH = 2;
    
    std::vector<std::pair<int, int>> moves = getPossibleMoves(board);
    
    if (moves.empty()) return {-1, -1, EMPTY};
    
    // 20% chance of mistake
    if (rand() % 5 == 0) {
        int idx = rand() % moves.size();
        return {moves[idx].first, moves[idx].second, color};
    }
    
    std::pair<int, int> bestMove = {-1, -1};
    int bestScore = -1000000;
    
    for (auto& move : moves) {
        Board tempBoard = board;
        tempBoard.placeStone(move.first, move.second, color);
        
        int score = minimax(tempBoard, DEPTH - 1, false, color);
        
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    
    return {bestMove.first, bestMove.second, color};
}

Move AI::getHardMove(Board& board, Stone color) {
    const int DEPTH = 3;
    
    std::vector<std::pair<int, int>> moves = getPossibleMoves(board);
    
    if (moves.empty()) return {-1, -1, EMPTY};
    
    std::pair<int, int> bestMove = {-1, -1};
    int bestScore = -1000000;
    int alpha = -1000000;
    int beta = 1000000;
    
    for (auto& move : moves) {
        Board tempBoard = board;
        tempBoard.placeStone(move.first, move.second, color);
        
        int score = minimaxAlphaBeta(tempBoard, DEPTH - 1, alpha, beta, false, color);
        
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
        
        alpha = std::max(alpha, bestScore);
    }
    
    return {bestMove.first, bestMove.second, color};
}

int AI::minimax(Board& board, int depth, bool maximizing, Stone aiColor) {
    if (depth == 0) {
        return evaluateBoard(board, aiColor);
    }
    
    Stone currentColor = maximizing ? aiColor : getOpponent(aiColor);
    std::vector<std::pair<int, int>> moves = getPossibleMoves(board);
    
    if (moves.empty()) {
        return evaluateBoard(board, aiColor);
    }
    
    int maxMoves = std::min((int)moves.size(), 12);
    
    if (maximizing) {
        int maxScore = -1000000;
        
        for (int i = 0; i < maxMoves; i++) {
            Board tempBoard = board;
            tempBoard.placeStone(moves[i].first, moves[i].second, currentColor);
            
            int score = minimax(tempBoard, depth - 1, false, aiColor);
            maxScore = std::max(maxScore, score);
        }
        
        return maxScore;
    } else {
        int minScore = 1000000;
        
        for (int i = 0; i < maxMoves; i++) {
            Board tempBoard = board;
            tempBoard.placeStone(moves[i].first, moves[i].second, currentColor);
            
            int score = minimax(tempBoard, depth - 1, true, aiColor);
            minScore = std::min(minScore, score);
        }
        
        return minScore;
    }
}

int AI::minimaxAlphaBeta(Board& board, int depth, int alpha, int beta, bool maximizing, Stone aiColor) {
    if (depth == 0) {
        return evaluateBoard(board, aiColor);
    }
    
    Stone currentColor = maximizing ? aiColor : getOpponent(aiColor);
    std::vector<std::pair<int, int>> moves = getPossibleMoves(board);
    
    if (moves.empty()) {
        return evaluateBoard(board, aiColor);
    }
    
    int maxMoves = std::min((int)moves.size(), 18);
    
    if (maximizing) {
        int maxScore = -1000000;
        
        for (int i = 0; i < maxMoves; i++) {
            Board tempBoard = board;
            tempBoard.placeStone(moves[i].first, moves[i].second, currentColor);
            
            int score = minimaxAlphaBeta(tempBoard, depth - 1, alpha, beta, false, aiColor);
            maxScore = std::max(maxScore, score);
            alpha = std::max(alpha, score);
            
            if (beta <= alpha) {
                break;
            }
        }
        
        return maxScore;
    } else {
        int minScore = 1000000;
        
        for (int i = 0; i < maxMoves; i++) {
            Board tempBoard = board;
            tempBoard.placeStone(moves[i].first, moves[i].second, currentColor);
            
            int score = minimaxAlphaBeta(tempBoard, depth - 1, alpha, beta, true, aiColor);
            minScore = std::min(minScore, score);
            beta = std::min(beta, score);
            
            if (beta <= alpha) {
                break;
            }
        }
        
        return minScore;
    }
}

int AI::evaluateBoard(Board& board, Stone aiColor) {
    Stone opponent = getOpponent(aiColor);
    int score = 0;
    
    int aiStones = 0, opponentStones = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.grid[i][j] == aiColor) aiStones++;
            else if (board.grid[i][j] == opponent) opponentStones++;
        }
    }
    score += (aiStones - opponentStones) * 10;
    
    if (aiColor == BLACK) {
        score += (board.blackCaptures - board.whiteCaptures) * 25;
    } else {
        score += (board.whiteCaptures - board.blackCaptures) * 25;
    }
    
    score += evaluateGroupLiberties(board, aiColor) * 5;
    score -= evaluateGroupLiberties(board, opponent) * 5;
    score += evaluateCenterControl(board, aiColor) * 3;
    score += evaluateStrategicPositions(board, aiColor) * 8;
    
    return score;
}

std::vector<std::pair<int, int>> AI::getPossibleMoves(Board& board) {
    std::vector<std::pair<int, int>> moves;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.isEmpty(i, j)) {
                moves.push_back({i, j});
            }
        }
    }
    
    sortMovesByStrategy(board, moves);
    return moves;
}

void AI::sortMovesByStrategy(Board& board, std::vector<std::pair<int, int>>& moves) {
    std::sort(moves.begin(), moves.end(), [&](std::pair<int, int> a, std::pair<int, int> b) {
        int scoreA = getMoveHeuristic(board, a.first, a.second);
        int scoreB = getMoveHeuristic(board, b.first, b.second);
        return scoreA > scoreB;
    });
}

int AI::getMoveHeuristic(Board& board, int x, int y) {
    int score = 0;
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (board.isValid(nx, ny) && board.grid[nx][ny] != EMPTY) {
            score += 5;
        }
    }
    
    int centerDist = abs(x - BOARD_SIZE/2) + abs(y - BOARD_SIZE/2);
    score += (BOARD_SIZE - centerDist) / 2;
    
    return score;
}

int AI::evaluateGroupLiberties(Board& board, Stone color) {
    int totalLiberties = 0;
    bool counted[BOARD_SIZE][BOARD_SIZE] = {false};
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.grid[i][j] == color && !counted[i][j]) {
                bool visited[BOARD_SIZE][BOARD_SIZE] = {false};
                int liberties = board.countLiberties(i, j, visited);
                
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (visited[x][y]) counted[x][y] = true;
                    }
                }
                
                totalLiberties += liberties;
            }
        }
    }
    
    return totalLiberties;
}

int AI::evaluateCenterControl(Board& board, Stone color) {
    int control = 0;
    int centerX = BOARD_SIZE / 2;
    int centerY = BOARD_SIZE / 2;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.grid[i][j] == color) {
                int dist = abs(i - centerX) + abs(j - centerY);
                control += (BOARD_SIZE - dist);
            }
        }
    }
    
    return control;
}

int AI::evaluateStrategicPositions(Board& board, Stone color) {
    int score = 0;
    int starPoints[] = {3, 9, 15};
    
    for (int i : starPoints) {
        for (int j : starPoints) {
            if (board.grid[i][j] == color) {
                score += 15;
            }
        }
    }
    
    int corners[][2] = {{3,3}, {3,15}, {15,3}, {15,15}};
    for (auto& corner : corners) {
        if (board.grid[corner[0]][corner[1]] == color) {
            score += 20;
        }
    }
    
    return score;
}

Stone AI::getOpponent(Stone color) {
    return (color == BLACK) ? WHITE : BLACK;
}