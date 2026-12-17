#ifndef NPC_HPP
#define NPC_HPP

#include "Entity.hpp"
#include "TextBox.hpp"
#include "Timer.hpp"

class Npc : public Entity
{
private:
    std::string name;
    std::vector<std::string> dialogue;
    static std::unique_ptr<TextBox> textbox;
    int animationIndex;
    float startTime = 0;
    int dialogueIndex;
    bool active;
public:
    Npc() = delete;
    Npc(StateAnimations& animations, const std::string& name);
    void interact(sf::RenderWindow& window, Entity* player);
    void renderDialogue(sf::RenderWindow& window, Entity* player) const;
    void setDialogue(const std::vector<std::string>& dialogue){this->dialogue = dialogue;}
    void action();
    void update(sf::RenderWindow& window, Entity* player);
    void move() override;
};
#endif