#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "AI.h"
#include <stack>
#include <string>

// Enumerations
enum GameMode { MENU, PVP, PVE };
enum GameState { PLAYING, FINISHED };

class Game {
public:
    Board board;
    GameMode mode;
    GameState state;
    Stone currentPlayer;
    std::stack<Move> moveHistory;
    std::stack<Move> redoStack;
    AI* ai;
    Difficulty difficulty;
    int passCount;
    
    // Ko rule tracking
    unsigned long long previousBoardHash;
    int koX, koY;
    
    Game();
    ~Game();
    
    void startNewGame(GameMode m, Difficulty d = EASY);
    bool makeMove(int x, int y);
    void pass();
    void undo();
    void redo();
    void saveGame(const std::string& filename);
    void loadGame(const std::string& filename);
    void checkGameEnd();
    
    bool isSuicideMove(int x, int y, Stone color);
    bool isKoViolation(int x, int y, const std::vector<std::pair<int, int>>& captured);
    unsigned long long calculateBoardHash();
};

#endif // GAME_H