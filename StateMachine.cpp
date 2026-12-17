#include "StateMachine.hpp"

Game* Node::GAME = nullptr;
Node::Node(const std::function<void()>& func, const std::string& id)
    : procedure(func), id(id) {}
void Node::run() {
    procedure();
}
//returns the current state id if not overrided.
std::string Node::getTransition() {
    return id;
}
StateMachine::StateMachine() {}
void StateMachine::add(std::shared_ptr<Node> node){
    machine.push_back(node);
}
bool StateMachine::exists(const std::string& id){
    for (const auto& state : machine){
        if (state->id == id){return true;}
    }
    return false;
}
std::shared_ptr<Node> StateMachine::get(const std::string& id) {
    if (!exists(id)){return nullptr;}
    for (const auto& state : machine){
        if (state->id == id){return state;}
    }
    return nullptr;
}
void StateMachine::transition(){
    std::string nextState = current->getTransition();
    if (nextState != current->id){
        Node::GAME->window.setView(sf::View(sf::FloatRect({0.0f, 0.0f}, {700.0f, 700.0f})));
        current = get(nextState);
    }
}
void StateMachine::setCurrent(const std::string& state){
    if (!exists(state)){return;}
    current = get(state);
}
void StateMachine::run(){
    current->run();
}