#ifndef SHADOWDRAWER_HPP
#define SHADOWDRAWER_HPP

#include <SFML/Graphics.hpp>
#include "Entity.hpp"
#include "Object.hpp"

namespace Shadow {
    void draw(sf::RenderWindow& window, Entity* entity);
    void draw(sf::RenderWindow& window, Object* object);
}

#endif