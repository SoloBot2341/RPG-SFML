#ifndef KEYBOARD_HPP
#define KEYBOARD_HPP
#include "pch.cpp"

class KeyBoard
{
private:
    static std::array<bool, sf::Keyboard::KeyCount> prevState;
public:
    static sf::Keyboard::Key eventKey;
    KeyBoard();
    bool isPressed(sf::Keyboard::Key key) const;
    bool isTriggered(sf::Keyboard::Key key) const;
};
#endif