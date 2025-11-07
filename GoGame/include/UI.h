#ifndef UI_H
#define UI_H

#include "Game.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>

const int CELL_SIZE = 35;
const int OFFSET = 50;
const int WINDOW_WIDTH = BOARD_SIZE * CELL_SIZE + 2 * OFFSET + 250;
const int WINDOW_HEIGHT = BOARD_SIZE * CELL_SIZE + 2 * OFFSET;

struct Settings {
    sf::Color boardColor;
    int stoneStyle;
    bool soundEnabled;
    bool musicEnabled;
    float soundVolume;
    float musicVolume;
    
    Settings();
};

struct Button {
    sf::RectangleShape shape;
    sf::Text text;
    std::string label;
    
    Button(float x, float y, float w, float h, std::string lbl, const sf::Font& font);
    bool isClicked(float mx, float my);
    void setHighlight(bool highlight);
};

class GameUI {
public:
    sf::RenderWindow window;
    Game game;
    sf::Font font;
    Settings settings;
    
    std::vector<Button*> menuButtons;
    std::vector<Button*> gameButtons;
    std::vector<Button*> settingsButtons;
    
    sf::SoundBuffer placeStoneBuffer;
    sf::SoundBuffer captureBuffer;
    sf::Sound sound;  // This is OK - sf::Sound has a default constructor in SFML 3
    sf::Music music;
    
    bool inSettings;
    bool showKoWarning;
    bool showCaptureNotification;
    int captureCount;
    sf::Clock notificationTimer;
    
    GameUI();
    ~GameUI();
    
    void run();
    void setupButtons();
    void setupAudio();
    void handleEvents();
    void handleClick(float mx, float my);
    void handleSettingsClick(float mx, float my);
    void render();
    
    void drawMenu();
    void drawBoard();
    void drawStones();
    void drawUI();
    void drawButtons();
    void drawSettings();
    void drawNotifications();
    
    void playPlaceSound();
    void playCaptureSound();
    void updateMusicVolume();
    void updateSoundVolume();
};

#endif // UI_H