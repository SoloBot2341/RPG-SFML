#include "KeyBoard.hpp"

std::array<bool, sf::Keyboard::KeyCount> KeyBoard::prevState = {};
KeyBoard::KeyBoard(){};

//checks the current state of key A - Z
bool KeyBoard::isTriggered(sf::Keyboard::Key key) const {

    bool currentlyPressed = sf::Keyboard::isKeyPressed(key);

    bool triggered = !prevState[static_cast<std::size_t>(key)] && currentlyPressed;

    prevState[static_cast<std::size_t>(key)] = currentlyPressed;

    return triggered;
}
bool KeyBoard::isPressed(sf::Keyboard::Key key) const {
    return sf::Keyboard::isKeyPressed(key);
}