#include "GamePlay.hpp"
#include "luaReader.hpp"

GamePlay::GamePlay() :
    Node([this]() { update(); }, "GamePlay") {
        Entity::globalTime = &Node::GAME->GlobalTime;
        player = Node::GAME->saveFile.loadPlayer();
        playerInv = std::make_shared<Inventory>(player);
        Area::player = this->player;
        Area::playerInv = this->playerInv;
        stateMachine = std::make_unique<StateMachine>(StateMachine());
        stateMachine->add(std::make_shared<Dunes>());
        stateMachine->add(playerInv);
        stateMachine->add(std::make_shared<EverGreenVillage>());
        stateMachine->setCurrent("EverGreenVillage");
        LuaReader reader; reader.loadScript("variables.lua");
        Area::camera = new Camera(player,  reader.getTableField("WORLDVIEW"), reader.getTableField("WORLDSIZE"), reader.getNumberField("ZOOM"));
}
void GamePlay::update(){
    Entity::deltaTime = Node::GAME->deltaTime;
    stateMachine->transition();
    stateMachine->run();
}
//This is for the game play node
std::string GamePlay::getTransition(){
    if (Node::GAME->keyboard->isPressed(sf::Keyboard::Key::M)){
        return "Menu";
    }
    return Node::id;
}
GamePlay::~GamePlay(){
    delete player;
    player = nullptr;
}