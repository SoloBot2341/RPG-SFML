#include "Area.hpp"
#include "Player.hpp"
#include "Inventory.hpp"
#include "MapLoader.hpp"
#include "Collision.hpp"
#include "Camera.hpp"
#include "Utilities.hpp"
#include "NpcLoader.hpp"
#include "Mob.hpp"
#include "ShadowDrawer.hpp"

Player* Area::player = nullptr;
std::shared_ptr<Inventory> Area::playerInv = nullptr;
Camera* Area::camera = nullptr;
Area::Area(const std::string& mapFileName, const std::string& mapEnmName, const std::string& mapObjName) : 
    Node([this]() { update(); }, ""){
        map = new MapLoader(mapFileName, mapEnmName, mapObjName);
        collisionDetector = new Collision();
        map->loadMobs(player);
    }
bool Area::openInv(){
    if (Node::GAME->keyboard->isTriggered(sf::Keyboard::Key::I)){
        return 1;
    }
    return 0;
}
void Area::loadNpc(Entities entity, const std::string& name, std::vector<std::unique_ptr<Npc>>& npcs, NpcLoader& npcLoader){
    npcs.push_back(std::make_unique<Npc>(Utilities::ENTITY_ANIMATION_VECTOR[entity], name));
    npcs.back()->setPosition(npcLoader.parsePosition(entity));
    npcs.back()->setDialogue(npcLoader.parseDialogue(entity));
}
void Area::update(){
    map->drawMap(Node::GAME->window, player);
    camera->update(Node::GAME->window);
    for (auto& npc : npcs){
        npc->update(Node::GAME->window, player);
    }
    collisionDetector->update(Node::GAME->window, map->getMobs(), player, map->getObjs(), map->getTiles(), npcs);
}   
Area::~Area(){
    delete map;
    map = nullptr;
    delete collisionDetector;
    collisionDetector = nullptr;
    delete camera;
    camera = nullptr;
}