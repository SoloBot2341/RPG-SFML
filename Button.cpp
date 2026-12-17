#include "Button.hpp"

// Default constructor
Button::Button(const std::string& filePath) : image(ImageLoader(filePath)){
    std::cout << filePath << '\n';
}

bool Button::isClicked(Mouse& mouse, MouseButton side) const {
    if (!hasCollision(mouse.getSprite())) {
        return false;
    }
    switch(side) {
        case MouseButton::Right: return mouse.clickedRight();
        case MouseButton::Left: return mouse.clickedLeft();
        case MouseButton::Middle: return mouse.clickedMiddle();
    }
    return false;
}
bool Button::hasCollision(const sf::Sprite& sprite) const {
    return image.sprite.getGlobalBounds().findIntersection(sprite.getGlobalBounds()).has_value();
}
void Button::setPosition(float x, float y) {
    image.sprite.setPosition({x, y});
}
sf::Sprite& Button::getSprite() {
    return image.sprite;
}
void Button::draw(sf::RenderWindow& window) {
    window.draw(image.sprite);
}