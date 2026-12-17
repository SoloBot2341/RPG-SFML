#include "Collision.hpp"

Collision::Collision() = default;

void Collision::drawTestRect(sf::RenderWindow& window, sf::RectangleShape shape) {
    shape.setFillColor(sf::Color(255, 0, 0, 100)); // Semi-transparent red
    window.draw(shape);
}
bool Collision::tileCollisionTest(const sf::FloatRect& rect, std::vector<Tile>& tiles) const {
    for (auto& tile : tiles) {
        if (tile.id != WATER) { continue; }
        sf::FloatRect tileBounds = tile.getAnimation()->getSprite().getGlobalBounds();
        if (rect.findIntersection(tileBounds)) {
            return true;
        }
    }
    return false;
}
bool Collision::objectCollisionTest(sf::RenderWindow& window, const sf::FloatRect& rect, std::vector<std::shared_ptr<Object>>& objs) {
    for (auto& obj : objs) {
        sf::FloatRect bounds = obj->getSprite().getGlobalBounds();
        sf::Vector2f size(
            bounds.size.x * 0.5f,
            bounds.size.y * 0.5f
        );
        sf::RectangleShape objRect(size);
        objRect.setOrigin({
            size.x / 2.f,
            size.y / 2.f
        });
        objRect.setPosition({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
        if (rect.findIntersection(objRect.getGlobalBounds())) {
            return true;
        }
    }
    return false;
}
void Collision::playerCollisions(sf::RenderWindow& window, Player* player, objsC objects, tilesC tiles, npcsC npcs, mobsC mobs) {
    sf::Vector2f oldPos = player->getPosition();
    if (player->pause){
        return;  // If the player is paused, skip movement
    }
    player->movementVector();
    player->move();
    sf::FloatRect playerRect = player->getRect();
    if (tileCollisionTest(playerRect, tiles)){
        player->setPosition(oldPos);
    }
    if (objectCollisionTest(window, playerRect, objects)){
        player->setPosition(oldPos);
    }
    if (npcCollisionTest(player, npcs)){
        player->setPosition(oldPos);
    }
    if (mobCollisionTest(player, mobs)){
        player->getStats().hp.second -= 1;
    }
    if (player->getPosition().x > 1030 || player->getPosition().x < -500){
        player->setPosition(oldPos);
    }
}
bool Collision::entityCollision(Entity* a, Entity* b) {
    sf::FloatRect rectA = a->getRect();
    sf::FloatRect rectB = sf::FloatRect(
        {b->getRect().position.x, b->getRect().position.y},
        {10.f, 25.f}
    );
    return rectA.findIntersection(rectB).has_value();
}
void Collision::damageCollision(Entity* a, Entity* b, float dmg){
    if (entityCollision(a, b)){
        b->getStats().hp.second -= dmg;
    }
}
bool Collision::npcCollisionTest(Entity* entity, std::vector<std::unique_ptr<Npc>>& npcs){
    for (auto& npc : npcs){
        if (entityCollision(entity, &*npc)){
            return true;
        }
    }
    return false;
}
bool Collision::mobCollisionTest(Entity* entity, std::vector<std::shared_ptr<Mob>>& mobs){    
    for (auto& mob : mobs){
        if (entityCollision(entity, &*mob)){
            return true;
        }
    }
    return false;
}
void Collision::mobCollisions(sf::RenderWindow& window, mobsC mobs, Player* player, objsC objects, tilesC tiles, npcsC npcs) {
    for (size_t i = 0; i < mobs.size(); ++i) {
        sf::Vector2f oldPos = mobs[i]->getPosition();
        if (mobs[i]->pause){
            continue;;  // If the mob is paused, skip movement
        }
        mobs[i]->patrol();
        mobs[i]->move();
        sf::FloatRect mobRect = mobs[i]->getRect();
        if (tileCollisionTest(mobRect, tiles)){
            mobs[i]->setPosition(oldPos);
        }  
        if (objectCollisionTest(window, mobRect, objects)){
            mobs[i]->setPosition(oldPos);
        }
        if (npcCollisionTest(&*mobs[i], npcs)){
            mobs[i]->setPosition(oldPos);
        }
        for (size_t j = 0; j < mobs.size(); ++j) {
            if (i != j && entityCollision(&*mobs[i], &*mobs[j])) {
                mobs[i]->setPosition(oldPos);
                break;  // Exit the loop if a collision is detected
            }
        }
    }
}
void Collision::update(sf::RenderWindow& window, mobsC mobs, Player* player, objsC objects, tilesC tiles, npcsC npcs) {
    playerCollisions(window, player, objects, tiles, npcs, mobs);
    mobCollisions(window, mobs, player, objects, tiles, npcs);
}