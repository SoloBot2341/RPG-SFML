#ifndef DAMAGECALC_HPP
#define DAMAGECALC_HPP

#include "Entity.hpp"

class DamageCalculator
{
public:
    DamageCalculator();
    float calc(Entity* a, Entity* b);
};

#endif