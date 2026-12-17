#ifndef GamePlay_HPP
#define GamePlay_HPP
#include "areas/EverGreenVillage.hpp"
#include "areas/Dunes.hpp"
#include "Player.hpp"
#include "Inventory.hpp"
#include "Collision.hpp"
#include "Camera.hpp"

class GamePlay : public Node
{
private:
    std::unique_ptr<StateMachine> stateMachine;
public:
    std::shared_ptr<Inventory> playerInv;
    Player* player;
    GamePlay();
    void update();
    std::string getTransition() override;
    ~GamePlay();
};
#endif