#include "EverGreenVillage.hpp"
#include "../NpcLoader.hpp"

EverGreenVillage::EverGreenVillage() : 
    Area("./maps/base/EverGreenVillage.txt", "./maps/enemies/evgMobs", "maps/objects/evgObjects"){
        Node::id = "EverGreenVillage";
        NpcLoader npcLoader("./npcs.lua");
        loadNpc(GALE, "Gale", Area::npcs, npcLoader);
        loadNpc(SHARLE, "Sharle", Area::npcs, npcLoader);
    }
std::string EverGreenVillage::getTransition(){
    if (Area::openInv()){
        return "Inventory";
    }
    return Node::id;
} 