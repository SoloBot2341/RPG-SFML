#ifndef MOB_HPP
#define MOB_HPP

#include "Entity.hpp"
#include <vector>

class Mob : public Entity
{
protected:
    std::vector<Item> items;
    Entity* player;
    int cycle;
    int sign;
    float startTime;
public:
    // Constructor
    Mob(StateAnimations& animations, Entity* player);

    // Virtual destructor for polymorphism
    virtual ~Mob() override = default;

    // Public interface
    void setItems(std::vector<Item>& mobDrops) { items = mobDrops; }
    std::vector<Item>& getItems() { return items; }
    void move();  // Must be implemented by derived

    // Behavior interface (override in subclasses)
    virtual void patrol();             // Can be overridden
    virtual Item dropItem();           // Can be overridden
    virtual void update(sf::RenderWindow& window); // Can be overridden
    virtual void findPlayer() {}       // Optional override
    float x();
    float y();
};

#endif
