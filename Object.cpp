#include "Object.hpp"
#include "ShadowDrawer.hpp"
//update item class present box

void drawInscribedRect(sf::RenderWindow& window, float r, float x, float y) {
    float side = r * std::sqrt(2.0f);
    sf::RectangleShape rect(sf::Vector2f(side, side));
    //rect.setOrigin(side / 2.0f, side / 2.0f);
    rect.setPosition({x, y});
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(2.0f);
    window.draw(rect);
}
bool Object::isDynamic(const Object& obj) {
    if (dynamic_cast<const DynamicObject*>(&obj) != nullptr) {
        return true;
    }
    return false;
}
StaticObject::StaticObject(const std::string& imagePath, short id) : image(imagePath){
    this->id = id;
} 
void StaticObject::update(sf::RenderWindow& window) {
    Shadow::draw(window, this);
    window.draw(getSprite());
}
DynamicObject::DynamicObject()=default;
DynamicObject::DynamicObject(const std::vector<Frame>& frames, short id){
    this->id = id;
    animation = std::make_shared<Animation>(frames);
}
void DynamicObject::update(sf::RenderWindow& window){
    Shadow::draw(window, this);
    render(window);
} 