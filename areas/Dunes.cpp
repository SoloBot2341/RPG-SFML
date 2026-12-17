#include "Dunes.hpp"

Dunes::Dunes() : 
    Area("./maps/base/Dunes.txt", "./maps/enemies/duneEnemies", "./maps/objects/duneObjects.txt"){
        Node::id = "Dunes";
    }

std::string Dunes::getTransition(){
    if (openInv()){
        return "Inventory";
    }
    return Node::id;
}