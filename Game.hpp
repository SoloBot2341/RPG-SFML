#ifndef GAME_HPP
#define GAME_HPP

#include "pch.cpp"
#include "KeyBoard.hpp"
#include "SaveFile.hpp"
#include "Timer.hpp"

// Forward declarations
class Node;
class StateMachine;
class Mouse;
class TextBox;


class Game {
private:
    StateMachine* stateMachine;
public:
    Game(unsigned int width, unsigned int height, const std::string& title, StateMachine* stateMachine);
    SaveFile saveFile;
    int Fps = 30;
    int windowWidth;
    int windowHeight;
    Timer GlobalTime;
    std::string title;
    sf::Font font;
    sf::Clock clock;
    sf::RenderWindow window;
    float deltaTime;
    std::unique_ptr<KeyBoard> keyboard;
    std::unique_ptr<Mouse> mouse;
    void close();
    void update();
    ~Game();
};
#endif // GAME_HPP