#ifndef MENU_HPP
#define MENU_HPP

#include "pch.hpp"
#include "ImageLoader.hpp"
#include "StateMachine.hpp"
#include "Button.hpp"

class Menu : public Node {
private:
    std::unordered_map<std::string, Button> buttons;
    ImageLoader menuImage;
public: 
    Menu(std::unordered_map<std::string, Button>& imageBook);
    std::string getTransition() override;
    void update();
    Button& getButton(const std::string& name);
};

#endif // MENU_HPP