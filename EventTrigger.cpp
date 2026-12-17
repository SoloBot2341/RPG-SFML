#include "EventTrigger.hpp"

EventTrigger::EventTrigger() = default;
EventTrigger::EventTrigger(const std::function<void()>& procedure, const std::function<void(bool&)>& trigger)
    : procedure(procedure), trigger(trigger){
    active = false;
}
void EventTrigger::update(){
    trigger(active);
    if (active){
        procedure();
    }
}