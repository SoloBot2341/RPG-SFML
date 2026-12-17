#ifndef STATEMACHINE_HPP
#define STATEMACHINE_HPP

#include "pch.hpp"
#include "Game.hpp"

//General definition of a state Node.
class Node {
private:
    std::function<void()> procedure;
public:
    std::string id;
    static Game* GAME;
    Node(const std::function<void()>& func, const std::string& id);
    void run();
    virtual std::string getTransition();
    virtual ~Node() = default;
};

//containter to manage node states.
class StateMachine {
private:
    std::vector<std::shared_ptr<Node>> machine;
    std::shared_ptr<Node> current;
public:
    StateMachine();
    void transition();
    void add(std::shared_ptr<Node> node);
    std::shared_ptr<Node> get(const std::string& id);
    bool exists(const std::string& id);
    void setCurrent(const std::string& state);
    std::shared_ptr<Node> getCurrent(){return current;}
    void run();
};

#endif // STATEMACHINE_HPP