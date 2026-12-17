#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Entity.hpp"

class Player : public Entity{
private:
    std::unique_ptr<KeyBoard> keyboard;
    std::unique_ptr<Item> equippedItems[5];
public:
    std::string location;
    sf::RectangleShape healthBar;
    Player(StateAnimations& animations);
    void move() override;
    void movementVector();
    void drawHpBar(sf::RenderWindow& window);
    void update(sf::RenderWindow& window);
};
#endif