#include "Game.hpp"
#include "StateMachine.hpp"
#include "Menu.hpp"
#include "Mouse.hpp"
#include "GamePlay.hpp"
#include "TextBox.hpp"

Game::Game(unsigned int width, unsigned int height, const std::string& title, StateMachine* stateMachine)
    : windowWidth(width), windowHeight(height), title(title) {
    Utilities();
    window.create(sf::VideoMode({width, height}), title);
    window.setMouseCursorVisible(false);
    window.setFramerateLimit(Fps);
    Node::GAME = this;
    saveFile = SaveFile("saves/save.json");
    keyboard = std::make_unique<KeyBoard>();
    this->stateMachine = stateMachine; 
    stateMachine->add(std::make_shared<Menu>(Utilities::menuImageBook));
    stateMachine->add(std::make_shared<GamePlay>());
    stateMachine->setCurrent("Menu");
    mouse = std::make_unique<Mouse>("assets/mouseImage.png");
    GlobalTime = Timer(0.0001);
}
void Game::update() {
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
            close();
        deltaTime = clock.restart().asSeconds();
        stateMachine->transition();
        window.clear(sf::Color::White);
        stateMachine->run();
        mouse->update(window);
        window.display();
        GlobalTime.update(deltaTime);
    }
}
void Game::close() {
    window.close();
    exit(0);
}
Game::~Game() {
    close();
}