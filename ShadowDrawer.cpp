#include "ShadowDrawer.hpp"
#include "luaReader.hpp"

namespace Shadow {

    void draw(sf::RenderWindow& window, Entity* entity) {
        if (!entity) return;
        LuaReader reader = LuaReader("variables.lua");
        std::vector<double> m = reader.getVectorField("magicVariables");
        auto size = entity->getCurrentAnimation()->getSprite().getGlobalBounds().size;
        sf::CircleShape shadow(size.x / 2.75f);
        sf::Vector2f position(entity->getPosition().x + m[0], entity->getPosition().y + m[1]);
        shadow.setPosition(position);
        shadow.setFillColor(sf::Color(0, 0, 0, 100)); // semi-transparent black
        window.draw(shadow);
    }

    void draw(sf::RenderWindow& window, Object* object) {
        if (!object) return;
        LuaReader reader = LuaReader("variables.lua");
        std::vector<double> m = reader.getVectorField("magicVariables");
        auto size = object->getSprite().getGlobalBounds().size;
        sf::CircleShape shadow(size.x / 2.25f);
        sf::Vector2f position(object->getPosition().x + m[0],object->getPosition().y + m[1]);
        shadow.setPosition(position);
        shadow.setFillColor(sf::Color(0, 0, 0, 100)); // semi-transparent black
        window.draw(shadow);
    }
}
