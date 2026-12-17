#include "Inventory.hpp"
#include "luaReader.hpp"
#include "TextBox.hpp"

Inventory::Inventory(Player* player) : Node([this]() { update(); }, "Inventory"), inventoryScreen("assets/InventoryScreen.png"){
    owner = player;
    canvasPos = LuaReader("variables.lua").getTableField("itemCanvasPos");
    addItemCanvas("assets/BookOfBeginnings.png");
}
std::string Inventory::getTransition(){
    if (Node::GAME->keyboard->isTriggered(sf::Keyboard::Key::I)){
        return owner->location;
    }
    return Node::id;
}
void Inventory::addItemCanvas(const std::string& filePath){
    itemCanvas.push_back(Button(filePath));
    itemCanvas.back().setPosition(canvasPos.x, canvasPos.y);
    canvases.push_back({Button(filePath), Item(false, "Book of Basic Magic", "", "")});
    canvases.back().first.setPosition(canvasPos.x, canvasPos.y);
}
void Inventory::update(){
    Node::GAME->window.draw(inventoryScreen.sprite);
    TextBox a;
    a.getText().setCharacterSize(10);
    a.getText().setFillColor(sf::Color::Black);
    for (auto& p : canvases){
        p.first.draw(Node::GAME->window);
        if (p.first.isClicked(*Node::GAME->mouse, MouseButton::Left)){
            a.setTextPosition({p.first.getSprite().getPosition().x, p.first.getSprite().getPosition().y + 50});
           a.quickMessage(Node::GAME->window, p.second.getName());
        }
    }
}