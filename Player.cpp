#include "player.hpp"
#include "utilities.hpp"
#include "luaReader.hpp"
#include "ShadowDrawer.hpp"
Player::Player(StateAnimations& animations) :  Entity(animations) {   
    keyboard = std::make_unique<KeyBoard>();
    Entity::setSpeed(LuaReader("variables.lua").getNumberField("PLAYERSPEED"));
    healthBar.setPosition({30, 10});
    healthBar.setFillColor({255, 0, 0});
}
//Sets delta and direction based on key presses
void Player::movementVector(){
    getDelta().y = -keyboard->isPressed(sf::Keyboard::Key::W) + keyboard->isPressed(sf::Keyboard::Key::S);
    getDelta().x = (-keyboard->isPressed(sf::Keyboard::Key::A) + keyboard->isPressed(sf::Keyboard::Key::D)) * .75f;
    fixDirection();
}
void Player::move(){
    const float length = std::sqrt(getDelta().x * getDelta().x + getDelta().y * getDelta().y);
    if (length > 0.0001f){
        getDelta().x /= length;
        getDelta().y /= length;
        Entity::setCurrentAnimation(direction);
        Entity::moveSprite({getDelta() * Entity::speed * Entity::deltaTime});
    }else{
        Entity::setCurrentAnimation(direction + 4);
    }
}
void Player::drawHpBar(sf::RenderWindow& window){
    sf::Vector2f playerPos = Entity::getPosition();
    float currentHp = Entity::getStats().hp.second; // current hp
    float maxHp = Entity::getStats().hp.first;  // max hp
    float barWidth = (currentHp / maxHp) * maxHp; // Scale properly
    healthBar.setSize({barWidth, 10});
    healthBar.setPosition({playerPos.x, playerPos.y - 30});  // Offset by 30 units above the player
    window.draw(healthBar);
}
void Player::update(sf::RenderWindow& window){
    Entity::draw(window);
    if (keyboard->isPressed(sf::Keyboard::Key::Space)){
        startJump();
    }
    drawHpBar(window);
    updateJump();
}