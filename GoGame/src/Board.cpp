#include "Board.h"
#include <cstdlib>

Board::Board() {
    reset();
}

void Board::reset() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    blackCaptures = 0;
    whiteCaptures = 0;
}

bool Board::isValid(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

bool Board::isEmpty(int x, int y) {
    return isValid(x, y) && grid[x][y] == EMPTY;
}

void Board::placeStone(int x, int y, Stone color) {
    if (isEmpty(x, y)) {
        grid[x][y] = color;
    }
}

void Board::removeStone(int x, int y) {
    grid[x][y] = EMPTY;
}

int Board::countLiberties(int x, int y, bool visited[BOARD_SIZE][BOARD_SIZE]) {
    if (!isValid(x, y) || visited[x][y]) return 0;
    
    visited[x][y] = true;
    Stone color = (Stone)grid[x][y];
    
    if (color == EMPTY) return 1;
    
    int liberties = 0;
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        
        if (!isValid(nx, ny)) continue;
        
        if (grid[nx][ny] == EMPTY) {
            liberties++;
        } else if (grid[nx][ny] == color && !visited[nx][ny]) {
            liberties += countLiberties(nx, ny, visited);
        }
    }
    
    return liberties;
}

std::vector<std::pair<int, int>> Board::captureGroup(int x, int y) {
    std::vector<std::pair<int, int>> captured;
    Stone color = (Stone)grid[x][y];
    
    captureGroupHelper(x, y, color, captured);
    return captured;
}

void Board::captureGroupHelper(int x, int y, Stone color, std::vector<std::pair<int, int>>& captured) {
    if (!isValid(x, y) || grid[x][y] != color) return;
    
    captured.push_back({x, y});
    grid[x][y] = EMPTY;
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        captureGroupHelper(x + dx[i], y + dy[i], color, captured);
    }
}

std::vector<std::pair<int, int>> Board::checkCapturesOptimized(int lastX, int lastY, Stone oppositeColor) {
    std::vector<std::pair<int, int>> allCaptured;
    bool alreadyChecked[BOARD_SIZE][BOARD_SIZE] = {false};
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        int nx = lastX + dx[i];
        int ny = lastY + dy[i];
        
        if (isValid(nx, ny) && 
            grid[nx][ny] == oppositeColor && 
            !alreadyChecked[nx][ny]) {
            
            bool visited[BOARD_SIZE][BOARD_SIZE] = {false};
            
            if (countLiberties(nx, ny, visited) == 0) {
                std::vector<std::pair<int, int>> captured = captureGroup(nx, ny);
                
                for (auto& pos : captured) {
                    alreadyChecked[pos.first][pos.second] = true;
                }
                
                allCaptured.insert(allCaptured.end(), captured.begin(), captured.end());
            } else {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (visited[x][y]) {
                            alreadyChecked[x][y] = true;
                        }
                    }
                }
            }
        }
    }
    
    return allCaptured;
}

int Board::calculateScore(Stone color) {
    int score = 0;
    bool visited[BOARD_SIZE][BOARD_SIZE] = {false};
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (grid[i][j] == color) {
                score++;
            } else if (grid[i][j] == EMPTY && !visited[i][j]) {
                if (belongsToTerritory(i, j, color, visited)) {
                    score++;
                }
            }
        }
    }
    
    if (color == BLACK) score += blackCaptures;
    else score += whiteCaptures;
    
    return score;
}

bool Board::belongsToTerritory(int x, int y, Stone color, bool visited[BOARD_SIZE][BOARD_SIZE]) {
    if (!isValid(x, y) || visited[x][y]) return true;
    if (grid[x][y] == color) return true;
    if (grid[x][y] != EMPTY) return false;
    
    visited[x][y] = true;
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        if (!belongsToTerritory(x + dx[i], y + dy[i], color, visited)) {
            return false;
        }
    }
    
    return true;
}