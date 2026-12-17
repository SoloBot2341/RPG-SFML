#ifndef COLLISION_HPP
#define COLLISION_HPP

#include "Player.hpp"
#include "Object.hpp"
#include "Tile.hpp"
#include "Npc.hpp"
#include "Mob.hpp"
using objsC =  std::vector<std::shared_ptr<Object>>&;
using tilesC = std::vector<Tile>&;
using npcsC = std::vector<std::unique_ptr<Npc>>&;
using mobsC = std::vector<std::shared_ptr<Mob>>&;
class Collision
{
public:
    Collision();
    void playerCollisions(sf::RenderWindow& window, Player* player, objsC objects, tilesC tiles, npcsC npcs, mobsC mobs);
    bool tileCollisionTest(const sf::FloatRect& rect,std::vector<Tile>& tiles) const;
    bool objectCollisionTest(sf::RenderWindow& window, const sf::FloatRect& rect, std::vector<std::shared_ptr<Object>>& objects);
    bool entityCollision(Entity* a, Entity* b);
    bool npcCollisionTest(Entity* player, npcsC npcs);
    bool mobCollisionTest( Entity* player, mobsC mobs);
    void mobCollisions(sf::RenderWindow& window, mobsC mobs, Player* player, objsC objects, tilesC tiles, npcsC npcs);
    // Entity a damages Entity b.
    void damageCollision(Entity* a, Entity* b, float dmg);
    void update(sf::RenderWindow& window, mobsC mobs, Player* player, objsC objects, tilesC tiles, npcsC npcs);
    void drawTestRect(sf::RenderWindow& window,  sf::RectangleShape shape);
};
#endif   