#ifndef AREA_HPP
#define AREA_HPP

#include "StateMachine.hpp"
#include "Npc.hpp"
#include "Mob.hpp"

class Player;
class Inventory;
class MapLoader;
class Collision;
class Camera;
class NpcLoader;

//general defenition of an Area
class Area : public Node
{
private:
    MapLoader* map;
    Collision* collisionDetector;
public:
    Area(const std::string& mapFileName, const std::string& mapEnms, const std::string& mapObjs);
    static Player* player;
    static std::shared_ptr<Inventory> playerInv;
    static Camera* camera;
    //std::vector<std::shared_ptr<Mob>>& mobs;
    MapLoader& getMap(){return *map;}
    bool openInv();
    void update();
    std::vector<std::unique_ptr<Npc>> npcs;
    void loadNpc(Entities entity, const std::string& name, std::vector<std::unique_ptr<Npc>>& npcs, NpcLoader& npcLoader);
    ~Area();
};
#endif