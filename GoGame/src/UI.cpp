#include "UI.h"
#include <iostream>

// Button Implementation
Button::Button(float x, float y, float w, float h, std::string lbl, const sf::Font& font) 
    : text(font), label(lbl) {
    shape.setPosition({x, y});
    shape.setSize({w, h});
    shape.setFillColor(sf::Color(100, 100, 100));
    shape.setOutlineThickness(2);
    shape.setOutlineColor(sf::Color::White);
    
    text.setString(lbl);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setPosition({
        x + (w - textBounds.size.x) / 2,
        y + (h - textBounds.size.y) / 2 - 5
    });
}

bool Button::isClicked(float mx, float my) {
    return shape.getGlobalBounds().contains({mx, my});
}

void Button::setHighlight(bool highlight) {
    if (highlight) {
        shape.setFillColor(sf::Color(150, 150, 150));
    } else {
        shape.setFillColor(sf::Color(100, 100, 100));
    }
}

Settings::Settings() 
    : boardColor(220, 179, 92), 
      stoneStyle(0), 
      soundEnabled(true), 
      musicEnabled(true), 
      soundVolume(50.0f), 
      musicVolume(30.0f) {}

GameUI::GameUI() 
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Go Game"),
      sound(placeStoneBuffer),  // Initialize sound with a buffer
      inSettings(false),
      showKoWarning(false),
      showCaptureNotification(false),
      captureCount(0) {
    
    if (!font.openFromFile("assets/fonts/arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) {
            std::cerr << "Error loading fallback font!" << std::endl;
        }
    }
    
    setupButtons();
    setupAudio();
}

GameUI::~GameUI() {
    for (auto btn : menuButtons) delete btn;
    for (auto btn : gameButtons) delete btn;
    for (auto btn : settingsButtons) delete btn;
}

void GameUI::run() {
    while (window.isOpen()) {
        handleEvents();
        render();
    }
}

void GameUI::setupButtons() {
    float menuY = 150;
    menuButtons.push_back(new Button(WINDOW_WIDTH/2 - 150, menuY, 300, 50, "Player vs Player", font));
    menuButtons.push_back(new Button(WINDOW_WIDTH/2 - 150, menuY + 80, 300, 50, "Player vs AI (Easy)", font));
    menuButtons.push_back(new Button(WINDOW_WIDTH/2 - 150, menuY + 160, 300, 50, "Player vs AI (Medium)", font));
    menuButtons.push_back(new Button(WINDOW_WIDTH/2 - 150, menuY + 240, 300, 50, "Player vs AI (Hard)", font));
    menuButtons.push_back(new Button(WINDOW_WIDTH/2 - 150, menuY + 320, 300, 50, "Exit", font));
    
    float btnX = BOARD_SIZE * CELL_SIZE + 2 * OFFSET + 25;
    gameButtons.push_back(new Button(btnX, 100, 200, 40, "New Game", font));
    gameButtons.push_back(new Button(btnX, 150, 200, 40, "Undo", font));
    gameButtons.push_back(new Button(btnX, 200, 200, 40, "Redo", font));
    gameButtons.push_back(new Button(btnX, 250, 200, 40, "Pass", font));
    gameButtons.push_back(new Button(btnX, 300, 200, 40, "Save Game", font));
    gameButtons.push_back(new Button(btnX, 350, 200, 40, "Load Game", font));
    gameButtons.push_back(new Button(btnX, 400, 200, 40, "Main Menu", font));
    
    settingsButtons.push_back(new Button(WINDOW_WIDTH/2 - 100, 400, 200, 50, "Back", font));
}

void GameUI::setupAudio() {
    if (!placeStoneBuffer.loadFromFile("assets/sounds/place.wav")) {
        std::cerr << "Warning: Could not load place stone sound" << std::endl;
    }
    if (!captureBuffer.loadFromFile("assets/sounds/capture.wav")) {
        std::cerr << "Warning: Could not load capture sound" << std::endl;
    }
    
    if (!music.openFromFile("assets/sounds/background.ogg")) {
        std::cerr << "Warning: Could not load background music" << std::endl;
    }
    
    music.setLooping(true);
    music.setVolume(settings.musicVolume);
    if (settings.musicEnabled) {
        music.play();
    }
}

void GameUI::handleEvents() {
    while (std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        
        if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePress->button == sf::Mouse::Button::Left) {
                float mx = mousePress->position.x;
                float my = mousePress->position.y;
                
                if (inSettings) {
                    handleSettingsClick(mx, my);
                } else {
                    handleClick(mx, my);
                }
            }
        }
    }
}

void GameUI::handleClick(float mx, float my) {
    // Menu state
    if (game.mode == MENU) {
        for (size_t i = 0; i < menuButtons.size(); i++) {
            if (menuButtons[i]->isClicked(mx, my)) {
                if (i == 0) { // Player vs Player
                    game.startNewGame(PVP);
                } else if (i == 1) { // Player vs AI (Easy)
                    game.startNewGame(PVE, EASY);
                } else if (i == 2) { // Player vs AI (Medium)
                    game.startNewGame(PVE, MEDIUM);
                } else if (i == 3) { // Player vs AI (Hard)
                    game.startNewGame(PVE, HARD);
                } else if (i == 4) { // Exit
                    window.close();
                }
            }
        }
        return;
    }
    
    // Game buttons
    for (size_t i = 0; i < gameButtons.size(); i++) {
        if (gameButtons[i]->isClicked(mx, my)) {
            if (i == 0) { // New Game
                game.startNewGame(game.mode, game.difficulty);
            } else if (i == 1) { // Undo
                game.undo();
            } else if (i == 2) { // Redo
                game.redo();
            } else if (i == 3) { // Pass
                game.pass();
            } else if (i == 4) { // Save Game
                game.saveGame("save.txt");
            } else if (i == 5) { // Load Game
                game.loadGame("save.txt");
            } else if (i == 6) { // Main Menu
                game.mode = MENU;
            }
            return;
        }
    }
    
    // Board click - check if it's not in the button area
    if (mx < BOARD_SIZE * CELL_SIZE + 2 * OFFSET) {
        if (game.state == PLAYING) {
            int col = (mx - OFFSET + CELL_SIZE/2) / CELL_SIZE;
            int row = (my - OFFSET + CELL_SIZE/2) / CELL_SIZE;
            
            if (game.board.isValid(row, col)) {
                if (game.makeMove(row, col)) {
                    playPlaceSound();
                    
                    // AI move if playing against AI and it's AI's turn
                    if (game.mode == PVE && game.currentPlayer == WHITE && game.state == PLAYING) {
                        Move aiMove = game.ai->getMove(game.board, WHITE);
                        if (aiMove.x != -1 && aiMove.y != -1) {
                            game.makeMove(aiMove.x, aiMove.y);
                            playPlaceSound();
                        }
                    }
                }
            }
        }
    }
}

void GameUI::handleSettingsClick(float mx, float my) {
    for (auto btn : settingsButtons) {
        if (btn->isClicked(mx, my)) {
            if (btn->label == "Back") {
                inSettings = false;
            }
        }
    }
}

void GameUI::render() {
    window.clear(sf::Color(50, 50, 50));
    
    if (inSettings) {
        drawSettings();
    } else if (game.mode == MENU) {
        drawMenu();
    } else {
        drawBoard();
        drawStones();
        drawUI();
        drawButtons();
        drawNotifications();
    }
    
    window.display();
}

void GameUI::drawMenu() {
    sf::Text title(font, "Go Game", 60);
    title.setFillColor(sf::Color::White);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition({(WINDOW_WIDTH - titleBounds.size.x) / 2, 100});
    window.draw(title);
    
    for (auto btn : menuButtons) {
        window.draw(btn->shape);
        window.draw(btn->text);
    }
}

void GameUI::drawBoard() {
    sf::RectangleShape board({BOARD_SIZE * CELL_SIZE, BOARD_SIZE * CELL_SIZE});
    board.setPosition({OFFSET, OFFSET});
    board.setFillColor(settings.boardColor);
    window.draw(board);
    
    // Grid lines
    for (int i = 0; i < BOARD_SIZE; i++) {
        sf::Vertex vLine[2];
        vLine[0].position = {static_cast<float>(OFFSET + i * CELL_SIZE), static_cast<float>(OFFSET)};
        vLine[0].color = sf::Color::Black;
        vLine[1].position = {static_cast<float>(OFFSET + i * CELL_SIZE), static_cast<float>(OFFSET + (BOARD_SIZE-1) * CELL_SIZE)};
        vLine[1].color = sf::Color::Black;
        window.draw(vLine, 2, sf::PrimitiveType::Lines);
        
        sf::Vertex hLine[2];
        hLine[0].position = {static_cast<float>(OFFSET), static_cast<float>(OFFSET + i * CELL_SIZE)};
        hLine[0].color = sf::Color::Black;
        hLine[1].position = {static_cast<float>(OFFSET + (BOARD_SIZE-1) * CELL_SIZE), static_cast<float>(OFFSET + i * CELL_SIZE)};
        hLine[1].color = sf::Color::Black;
        window.draw(hLine, 2, sf::PrimitiveType::Lines);
    }
    
    // Star points
    int starPoints[] = {3, 9, 15};
    for (int i : starPoints) {
        for (int j : starPoints) {
            sf::CircleShape star(3);
            star.setPosition({OFFSET + i * CELL_SIZE - 3.f, OFFSET + j * CELL_SIZE - 3.f});
            star.setFillColor(sf::Color::Black);
            window.draw(star);
        }
    }
}

void GameUI::drawStones() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Stone stone = (Stone)game.board.grid[row][col];
            if (stone != EMPTY) {
                sf::CircleShape stoneShape(CELL_SIZE / 2.f - 2);
                stoneShape.setPosition({
                    OFFSET + col * CELL_SIZE - CELL_SIZE/2.f + 2,
                    OFFSET + row * CELL_SIZE - CELL_SIZE/2.f + 2
                });
                
                if (stone == BLACK) {
                    stoneShape.setFillColor(sf::Color::Black);
                    stoneShape.setOutlineColor(sf::Color(50, 50, 50));
                } else {
                    stoneShape.setFillColor(sf::Color::White);
                    stoneShape.setOutlineColor(sf::Color(200, 200, 200));
                }
                stoneShape.setOutlineThickness(1);
                
                window.draw(stoneShape);
            }
        }
    }
}

void GameUI::drawUI() {
    float uiX = BOARD_SIZE * CELL_SIZE + 2 * OFFSET + 10;
    float uiY = 500;
    
    // Current player (only show if game is playing)
    if (game.state == PLAYING) {
        std::string playerText = "Current Turn: ";
        playerText += (game.currentPlayer == BLACK) ? "Black" : "White";
        sf::Text currentPlayer(font, playerText, 18);
        currentPlayer.setPosition({uiX, uiY});
        currentPlayer.setFillColor(sf::Color::Black);
        window.draw(currentPlayer);
    }
    
    // Captures
    sf::Text blackCaptures(font, "Black Captures: " + std::to_string(game.board.blackCaptures), 18);
    blackCaptures.setPosition({uiX, uiY + 30});
    blackCaptures.setFillColor(sf::Color::Black);
    window.draw(blackCaptures);
    
    sf::Text whiteCaptures(font, "White Captures: " + std::to_string(game.board.whiteCaptures), 18);
    whiteCaptures.setPosition({uiX, uiY + 60});
    whiteCaptures.setFillColor(sf::Color::Black);
    window.draw(whiteCaptures);
    
    // Always show current scores
    int blackScore = game.board.calculateScore(BLACK);
    int whiteScore = game.board.calculateScore(WHITE);
    
    sf::Text blackScoreText(font, "Black Score: " + std::to_string(blackScore), 18);
    blackScoreText.setPosition({uiX, uiY + 100});
    blackScoreText.setFillColor(sf::Color::Black);
    window.draw(blackScoreText);
    
    sf::Text whiteScoreText(font, "White Score: " + std::to_string(whiteScore), 18);
    whiteScoreText.setPosition({uiX, uiY + 130});
    whiteScoreText.setFillColor(sf::Color::Black);
    window.draw(whiteScoreText);
    
    // Game Over display
    if (game.state == FINISHED) {
        sf::Text gameOver(font, "GAME OVER!", 24);
        gameOver.setFillColor(sf::Color::Red);
        gameOver.setStyle(sf::Text::Bold);
        gameOver.setPosition({uiX, uiY + 170});
        window.draw(gameOver);
        
        sf::Text winner(font, "", 20);
        winner.setStyle(sf::Text::Bold);
        
        if (blackScore > whiteScore) {
            winner.setString("Black Wins!");
            winner.setFillColor(sf::Color::Black);
        } else if (whiteScore > blackScore) {
            winner.setString("White Wins!");
            winner.setFillColor(sf::Color::White);
            winner.setOutlineColor(sf::Color::Black);
            winner.setOutlineThickness(1);
        } else {
            winner.setString("Draw!");
            winner.setFillColor(sf::Color(100, 100, 100));
        }
        
        winner.setPosition({uiX, uiY + 210});
        window.draw(winner);
        
        // Score difference
        int diff = std::abs(blackScore - whiteScore);
        sf::Text margin(font, "Margin: " + std::to_string(diff) + " points", 16);
        margin.setFillColor(sf::Color::Black);
        margin.setPosition({uiX, uiY + 245});
        window.draw(margin);
    }
}

void GameUI::drawButtons() {
    for (auto btn : gameButtons) {
        window.draw(btn->shape);
        window.draw(btn->text);
    }
}

void GameUI::drawSettings() {
    sf::Text title(font, "Settings", 40);
    title.setFillColor(sf::Color::White);
    title.setPosition({WINDOW_WIDTH/2.f - 80, 50});
    window.draw(title);
    
    sf::Text soundText(font, "Sound: " + std::string(settings.soundEnabled ? "ON" : "OFF"), 24);
    soundText.setPosition({WINDOW_WIDTH/2.f - 100, 150});
    soundText.setFillColor(sf::Color::White);
    window.draw(soundText);
    
    sf::Text musicText(font, "Music: " + std::string(settings.musicEnabled ? "ON" : "OFF"), 24);
    musicText.setPosition({WINDOW_WIDTH/2.f - 100, 200});
    musicText.setFillColor(sf::Color::White);
    window.draw(musicText);
    
    for (auto btn : settingsButtons) {
        window.draw(btn->shape);
        window.draw(btn->text);
    }
}

void GameUI::drawNotifications() {
    if (showKoWarning && notificationTimer.getElapsedTime().asSeconds() < 2) {
        sf::Text warning(font, "Ko rule violation!", 24);
        warning.setFillColor(sf::Color::Red);
        warning.setPosition({WINDOW_WIDTH/2.f - 100, WINDOW_HEIGHT - 100.f});
        window.draw(warning);
    }
    
    if (showCaptureNotification && notificationTimer.getElapsedTime().asSeconds() < 2) {
        sf::Text capture(font, "Captured " + std::to_string(captureCount) + " stones!", 24);
        capture.setFillColor(sf::Color::Yellow);
        capture.setPosition({WINDOW_WIDTH/2.f - 120, WINDOW_HEIGHT - 150.f});
        window.draw(capture);
    }
}

void GameUI::playPlaceSound() {
    if (settings.soundEnabled) {
        sound.setBuffer(placeStoneBuffer);
        sound.setVolume(settings.soundVolume);
        sound.play();
    }
}

void GameUI::playCaptureSound() {
    if (settings.soundEnabled) {
        sound.setBuffer(captureBuffer);
        sound.setVolume(settings.soundVolume);
        sound.play();
    }
}

void GameUI::updateMusicVolume() {
    music.setVolume(settings.musicVolume);
}

void GameUI::updateSoundVolume() {
    sound.setVolume(settings.soundVolume);
}