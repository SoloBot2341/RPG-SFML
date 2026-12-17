#ifndef ROLLIETIK_HPP
#define ROLLIETIK_HPP

#include "../Mob.hpp"

class RollieTik : public Mob
{
public:
    // Constructor should be public
    RollieTik(StateAnimations& stateAnimations, Entity* player);
};

#endif // ROLLIETIK_HPP
