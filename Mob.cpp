#include "mob.hpp"
#include "utilities.hpp"
#include <cmath>

Mob::Mob(StateAnimations& stateAnimations, Entity* player) : Entity(stateAnimations){
    this->player = player;
    Entity::direction = 0;
    Entity::speed = 30;
    cycle = 0;
    sign = 1;
}
Item Mob::dropItem(){
    return items[0];
}
float Mob::x(){
    float x_pos = getPosition().x;
    float elapsed = globalTime->getElapsedTime(startTime);
    return std::cos(elapsed);
} 
float Mob::y(){
    float y_pos = getPosition().y;
    float elapsed = globalTime->getElapsedTime(startTime);
    return std::sin(elapsed);
}
void Mob::patrol() {
    float speed = 3.0f; 
    float dx = speed * x();
    float dy = speed * y();
    getDelta() = {dx, dy};
    fixDirection();
}
void Mob::move(){
    Entity::setCurrentAnimation(direction);
    Entity::moveSprite({getDelta() * Entity::speed * Entity::deltaTime});
}
void Mob::update(sf::RenderWindow& window){
    if (startTime >= 50)
        startTime = globalTime->currentTime;
    Entity::draw(window);
}