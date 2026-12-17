#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "pch.hpp"
#include "ImageLoader.hpp"
#include "KeyBoard.hpp"
#include "Stats.hpp"
#include "Animation.hpp"
#include "Item.hpp"
#include "TImer.hpp"

using StateAnimations = std::array<std::unique_ptr<Animation>, 8>;
enum Directions{SOUTH, EAST, WEST, NORTH};
inline Directions getOpposite(Directions dir){
    switch (dir){
        case(SOUTH):return NORTH;case(NORTH):return SOUTH;case(WEST):return EAST;case(EAST):return WEST;
    }
    return dir;
}
class Entity
{
private:
    StateAnimations stateAnimations;
    Stats stats;
    Animation* currentAnimation;
    std::unique_ptr<Weapon> weapon;
    sf::Vector2f delta;
    float jumpStartTime = -1.0f;
    float jumpInitialY = 0.0f;
    const float jumpDuration = 0.5f; 
    const float jumpPeak = 64.0f;
    bool isJumping = false;
    float quadraticWithPeak(float a, float P, float duration, float t);
public:
    bool pause;
    float speed;  
    static float deltaTime;
    static Timer* globalTime; // reference to global Timer
    int direction;
    Entity(StateAnimations& stateAnimations);
    virtual void move();
    //draw the cuurect animation state.
    void draw(sf::RenderWindow& window);
    void setPosition(sf::Vector2f position);
    void setStats(Stats stats){this->stats = stats;};
    void setCurrentAnimation(int animationIndex);
    void fixDirection();
    Animation* getCurrentAnimation(){return currentAnimation;};
    void moveSprite(sf::Vector2f movement);
    sf::Sprite& getSprite(){return currentAnimation->getSprite();}
    Stats& getStats(){return stats;};
    sf::FloatRect getRect(){return getSprite().getGlobalBounds();}
    sf::Vector2f getPosition(){return currentAnimation->getSprite().getPosition();}; //gets entity's current position
    void setSpeed(float spd){this->speed = spd;};
    void setWeapon(Weapon obj){this->weapon = std::make_unique<Weapon>(obj);};
    sf::Vector2f& getDelta(){return delta;};
    void injured(){};
    void startJump();              // begins jump
    void updateJump();             // updates jump height frame by frame
    virtual ~Entity(){}
};
#endif