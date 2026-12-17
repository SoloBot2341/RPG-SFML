#include "Entity.hpp"
#include "Utilities.hpp"
#include "ShadowDrawer.hpp"

float Entity::deltaTime = 1.0;
Timer* Entity::globalTime = nullptr;
Entity::Entity(StateAnimations& stateAnimations)
{
    this->stateAnimations = std::move(stateAnimations);
    currentAnimation = &*this->stateAnimations[idleN];
    direction = NORTH;
    pause = false;
    
};
void Entity::fixDirection(){
    direction = delta.y == 0 ? direction : (delta.y < 0) ? NORTH : SOUTH;
    direction = delta.x == 0 ? direction : (delta.x < 0) ? EAST : WEST;
}
void Entity::draw(sf::RenderWindow& window){
    if (currentAnimation == nullptr){
        std::cout << "npc current animation == nullptr\n";
        exit(0);
    }
    Shadow::draw(window, this);
    currentAnimation->update(window);
}
void Entity::setPosition(sf::Vector2f position){
    for (auto& animation : stateAnimations){
        animation->setPosition(position);
    }
}
void Entity::setCurrentAnimation(int animationIndex){
    if (currentAnimation == &*stateAnimations[animationIndex]){
        return;
    }
    currentAnimation = &*stateAnimations.at(animationIndex);
}
//moves all sprites in each animation object in state animations.
void Entity::moveSprite(sf::Vector2f movement){
    for (auto& animation : stateAnimations){
        animation->getSprite().move(movement);
    }
}
void Entity::startJump()
{
    if (!isJumping && globalTime)
    {
        jumpStartTime = globalTime->currentTime;
        jumpInitialY = getPosition().y;
        isJumping = true;
    }
}
 float Entity::quadraticWithPeak(float a, float P, float duration, float t)
    {
        t = std::clamp(t, 0.0f, duration); // ensure t is within 0..duration
        float m = 4.0f * P / (duration * duration);
        float height = -m * (t - a) * (t - a) + P;
        return std::max(0.0f, height); // prevent negative height
    }

void Entity::updateJump()
{
        if (!isJumping || !globalTime) return;

        float elapsed = globalTime->getElapsedTime(jumpStartTime);
        float peakTime = jumpDuration / 2.0f;
        std::cout << jumpDuration << '\n';
        float height = quadraticWithPeak(peakTime, jumpPeak, jumpDuration, elapsed);

        std::cout << "height: " << height << "  Elapsed time: " << elapsed << '\n';

        if (height <= 0.0f || elapsed >= jumpDuration)
        {
            isJumping = false;
            moveSprite({0.0f, jumpInitialY - getPosition().y});
            return;
        }
        float newY = jumpInitialY - height;
        float deltaY = newY - getPosition().y;
        moveSprite({0.0f, deltaY});
}
void Entity::move(){}