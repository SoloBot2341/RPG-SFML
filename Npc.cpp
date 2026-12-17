#include "Npc.hpp"
#include "Keyboard.hpp"
#include "Utilities.hpp"

std::unique_ptr<TextBox> Npc::textbox = std::make_unique<TextBox>("assets/font.ttf");
Npc::Npc(StateAnimations& animations, const std::string& name)
    : Entity(animations), name(name), dialogueIndex(0) {
    Entity::direction = SOUTH;
    setCurrentAnimation(SOUTH + 4);
    active = false;
    animationIndex = 0;
}
void Npc::move(){
    if (globalTime->getElapsedTime(startTime) == 200){
        animationIndex = Utilities().getRandomNumber(0, 3) + Utilities().getRandomNumber(0, 4);
        startTime = globalTime->currentTime;
    }
    setCurrentAnimation(animationIndex);
}
void Npc::interact(sf::RenderWindow& window, Entity* entity){
    if (Utilities().inRange(entity->getPosition(), this->getPosition(), 80)) {
        active = false;
        dialogueIndex *= dialogueIndex >= (static_cast<int>(dialogue.size()) - 1);
        return;
    }
    bool isPressed = KeyBoard().isTriggered(sf::Keyboard::Key::E);
    if (!active && isPressed) {
        active = true;
        entity->pause = true;
    } else if (active && isPressed) {
        dialogueIndex++;
        active = dialogueIndex < static_cast<int>(dialogue.size());
    }
    if (dialogueIndex >= static_cast<int>(dialogue.size())) {
        dialogueIndex = static_cast<int>(dialogue.size()) - 1;
        entity->pause = false;
    }
}
void Npc::renderDialogue(sf::RenderWindow& window, Entity* entity) const {
    float x = entity->getPosition().x;
    float y = entity->getPosition().y;
    textbox->setTextBoxSpritePosition({x - 310.0f, y + 100.0f});
    textbox->setLabelPosition({x - 300.0f, y + 102.0f});
    textbox->setTextPosition({x - 300.0f, y + 120.0f});
    textbox->update(window, dialogue[dialogueIndex], name + ":");
}
void Npc::update(sf::RenderWindow& window, Entity* entity){
    interact(window, entity);
    if (active){
        renderDialogue(window, entity);
        setCurrentAnimation(getOpposite(Directions(entity->direction)) + 4);
    }else{
        move();
    }
    Entity::draw(window);
}