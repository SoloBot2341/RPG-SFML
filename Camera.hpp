#ifndef CAMERA_HPP
#define CAMERA_HPP
#include <SFML/Graphics.hpp>
#include "Entity.hpp"

class Camera {
private:
    void clamp();
    sf::View view;
    sf::View defaultView;
    Entity* entity;
    float zoom;
    sf::Vector2f viewSize;
    sf::Vector2f worldSize;
    sf::Vector2f origin = {350, 350};
public:
    Camera(Entity* entity, sf::Vector2f viewSize, sf::Vector2f worldSize, float zoom);
    void update(sf::RenderWindow& window);
    void toOrigin(sf::RenderWindow& window);
    bool off;
};
#endif // CAMERA_HPP