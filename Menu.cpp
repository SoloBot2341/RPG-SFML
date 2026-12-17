#include "Menu.hpp"

Menu::Menu(std::unordered_map<std::string, Button>& buttonBook)
: Node([this]() { update(); }, "Menu"), buttons(buttonBook),  menuImage(ImageLoader("assets/menuimages/menuScreen.png")){
    getButton("Play").setPosition(200, 300);
    getButton("Settings").setPosition(200, 415);
    getButton("GameSlots").setPosition(200, 530);
}
Button& Menu::getButton(const std::string& name){
    if (!buttons.count(name)){
        std::cout << "Id for this button not found\n";
    }
    return buttons.at(name);
}
void Menu::update(){
    Node::GAME->window.draw(menuImage.getSprite());
    for (auto& button : buttons){
        button.second.draw(Node::GAME->window);
    }
}
std::string Menu::getTransition(){
    if (getButton("Play").isClicked(*Node::GAME->mouse, MouseButton::Left)){
        return "GamePlay";
    }
    return "Menu";
}