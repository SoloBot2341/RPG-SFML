#include "Mouse.hpp"

Mouse::Mouse(const std::string& textureFilePath) : image(textureFilePath), sprite(image.getSprite()){}
bool Mouse::clickedLeft(){
    return  sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
}
bool Mouse::clickedRight(){
    return  sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
}
bool Mouse::clickedMiddle(){
    return  sf::Mouse::isButtonPressed(sf::Mouse::Button::Middle);
}
sf::Sprite& Mouse::getSprite(){
    return sprite;
}
void Mouse::update(sf::RenderWindow& window){
    sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
    sf::Vector2f worldPos = window.mapPixelToCoords(mousePosition);
    sprite.setPosition({worldPos.x, worldPos.y});
    window.draw(sprite);
}