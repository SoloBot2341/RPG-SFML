#ifndef EVENT_TRIGGER_HPP
#define EVENT_TRIGGER_HPP

#include "pch.hpp"

class EventTrigger
{
public:
    EventTrigger();
    EventTrigger(const std::function<void()>& procedure, const std::function<void(bool&)>& trigger);
    bool active;
    std::function<void()> procedure;
    std::function<void(bool&)> trigger;
    void update();
};
#endif // EVENT_TRIGGER_HPP
