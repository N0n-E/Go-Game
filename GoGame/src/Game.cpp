#include "Game.h"
#include <fstream>
#include <cmath>

Game::Game() : mode(MENU), state(PLAYING), currentPlayer(BLACK), ai(nullptr), 
               difficulty(EASY), passCount(0), previousBoardHash(0), koX(-1), koY(-1) {}

Game::~Game() {
    if (ai) delete ai;
}

void Game::startNewGame(GameMode m, Difficulty d) {
    mode = m;
    state = PLAYING;
    difficulty = d;
    currentPlayer = BLACK;
    passCount = 0;
    previousBoardHash = 0;
    koX = -1;
    koY = -1;
    board.reset();
    
    while (!moveHistory.empty()) moveHistory.pop();
    while (!redoStack.empty()) redoStack.pop();
    
    if (mode == PVE) {
        if (ai) delete ai;
        ai = new AI(d);
    }
}

unsigned long long Game::calculateBoardHash() {
    unsigned long long hash = 0;
    unsigned long long p = 31;
    unsigned long long m = 1e9 + 9;
    unsigned long long p_pow = 1;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            hash = (hash + (board.grid[i][j] + 1) * p_pow) % m;
            p_pow = (p_pow * p) % m;
        }
    }
    
    return hash;
}

bool Game::isSuicideMove(int x, int y, Stone color) {
    // Temporarily place stone
    board.grid[x][y] = color;
    
    // Check if this group has liberties
    bool visited[BOARD_SIZE][BOARD_SIZE] = {false};
    int liberties = board.countLiberties(x, y, visited);
    
    // Check if this move captures opponent stones
    Stone opposite = (color == BLACK) ? WHITE : BLACK;
    bool capturesOpponent = false;
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        
        if (board.isValid(nx, ny) && board.grid[nx][ny] == opposite) {
            bool oppVisited[BOARD_SIZE][BOARD_SIZE] = {false};
            if (board.countLiberties(nx, ny, oppVisited) == 0) {
                capturesOpponent = true;
                break;
            }
        }
    }
    
    // Remove temporary stone
    board.grid[x][y] = EMPTY;
    
    // Suicide if no liberties and doesn't capture opponent
    return (liberties == 0 && !capturesOpponent);
}

bool Game::isKoViolation(int x, int y, const std::vector<std::pair<int, int>>& captured) {
    // Ko only applies if exactly one stone was captured
    if (captured.size() != 1) {
        koX = -1;
        koY = -1;
        return false;
    }
    
    // Check if this move would recreate the previous board state
    unsigned long long currentHash = calculateBoardHash();
    
    if (currentHash == previousBoardHash) {
        // This is a Ko violation
        koX = x;
        koY = y;
        return true;
    }
    
    koX = -1;
    koY = -1;
    return false;
}

bool Game::makeMove(int x, int y) {
    if (state == FINISHED) return false;
    if (!board.isEmpty(x, y)) return false;
    
    // Check suicide rule
    if (isSuicideMove(x, y, currentPlayer)) {
        return false;
    }
    
    // Save previous board state for Ko detection
    unsigned long long hashBeforeMove = calculateBoardHash();
    
    Move move = {x, y, currentPlayer};
    board.placeStone(x, y, currentPlayer);
    
    Stone opposite = (currentPlayer == BLACK) ? WHITE : BLACK;
    std::vector<std::pair<int, int>> captured = board.checkCapturesOptimized(x, y, opposite);
    
    // Check Ko rule
    if (isKoViolation(x, y, captured)) {
        // Revert the move
        board.removeStone(x, y);
        return false;
    }
    
    move.capturedStones = captured;
    
    if (currentPlayer == BLACK) {
        board.blackCaptures += captured.size();
    } else {
        board.whiteCaptures += captured.size();
    }
    
    moveHistory.push(move);
    while (!redoStack.empty()) redoStack.pop();
    
    // Update previous hash for next Ko check
    previousBoardHash = hashBeforeMove;
    
    currentPlayer = opposite;
    passCount = 0;
    
    checkGameEnd();
    
    return true;
}

void Game::checkGameEnd() {
    int totalStones = 0;
    int totalCells = BOARD_SIZE * BOARD_SIZE;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.grid[i][j] != EMPTY) {
                totalStones++;
            }
        }
    }
    
    if (totalStones >= totalCells * 0.95) {
        state = FINISHED;
        return;
    }
    
    if (board.blackCaptures >= 50 || board.whiteCaptures >= 50) {
        state = FINISHED;
        return;
    }
    
    int blackScore = board.calculateScore(BLACK);
    int whiteScore = board.calculateScore(WHITE);
    
    if (abs(blackScore - whiteScore) >= 100) {
        state = FINISHED;
        return;
    }
}

void Game::pass() {
    passCount++;
    currentPlayer = (currentPlayer == BLACK) ? WHITE : BLACK;
    koX = -1;
    koY = -1;
    previousBoardHash = 0;
    
    if (passCount >= 2) {
        state = FINISHED;
    }
}

void Game::undo() {
    if (moveHistory.empty()) return;
    
    Move last = moveHistory.top();
    moveHistory.pop();
    
    board.removeStone(last.x, last.y);
    
    for (auto& pos : last.capturedStones) {
        Stone opposite = (last.color == BLACK) ? WHITE : BLACK;
        board.grid[pos.first][pos.second] = opposite;
    }
    
    if (last.color == BLACK) {
        board.blackCaptures -= last.capturedStones.size();
    } else {
        board.whiteCaptures -= last.capturedStones.size();
    }
    
    redoStack.push(last);
    currentPlayer = last.color;
    state = PLAYING;
    passCount = 0;
    koX = -1;
    koY = -1;
    previousBoardHash = 0;
}

void Game::redo() {
    if (redoStack.empty()) return;
    
    Move move = redoStack.top();
    redoStack.pop();
    
    board.placeStone(move.x, move.y, move.color);
    
    for (auto& pos : move.capturedStones) {
        board.removeStone(pos.first, pos.second);
    }
    
    if (move.color == BLACK) {
        board.blackCaptures += move.capturedStones.size();
    } else {
        board.whiteCaptures += move.capturedStones.size();
    }
    
    moveHistory.push(move);
    currentPlayer = (move.color == BLACK) ? WHITE : BLACK;
}

void Game::saveGame(const std::string& filename) {
    std::ofstream file(filename);
    
    file << (int)mode << " " << (int)currentPlayer << " " << (int)difficulty << "\n";
    file << board.blackCaptures << " " << board.whiteCaptures << "\n";
    file << previousBoardHash << " " << koX << " " << koY << "\n";
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            file << board.grid[i][j] << " ";
        }
        file << "\n";
    }
    
    file.close();
}

void Game::loadGame(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    int m, p, d;
    file >> m >> p >> d;
    mode = (GameMode)m;
    currentPlayer = (Stone)p;
    difficulty = (Difficulty)d;
    
    file >> board.blackCaptures >> board.whiteCaptures;
    file >> previousBoardHash >> koX >> koY;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            file >> board.grid[i][j];
        }
    }
    
    file.close();
    
    if (mode == PVE) {
        if (ai) delete ai;
        ai = new AI(difficulty);
    }
}