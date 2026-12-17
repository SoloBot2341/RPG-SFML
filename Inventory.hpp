#ifndef Inventory_HPP
#define Inventory_HPP
#include "Item.hpp"
#include "StateMachine.hpp"
#include "Button.hpp"

using itemBook = std::unordered_map<std::string, std::pair<Item, int>>;
using Canvas = std::pair<Button, Item>; 

class Inventory : public Node
{
  private:
    std::vector<Button> itemCanvas;
    ImageLoader inventoryScreen;
    sf::Vector2f canvasPos;
    std::vector<Canvas> canvases;
  public:
    Player* owner;
    std::unique_ptr<itemBook> inventory;
    Inventory(Player* player);
    std::string getTransition() override;
    void update();
    void addItemCanvas(const std::string& filePath);
};

#endif