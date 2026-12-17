#include "Camera.hpp"
#include <algorithm>  // For std::max and std::min

Camera::Camera(Entity* entity, sf::Vector2f viewSize, sf::Vector2f worldSize, float zoom)
    : entity(entity),
      viewSize(viewSize),
      worldSize(worldSize),
      zoom(zoom),
      defaultView(sf::FloatRect({0.0f, 0.0f}, {700.0f, 700.0f})),
      view(sf::FloatRect({0.0f, 0.0f}, viewSize))
{
    view.zoom(zoom);
}
void Camera::clamp() {
    sf::Vector2f position = view.getCenter();
    float halfWidth = (viewSize.x) / 1.5f;
    float halfHeight = (viewSize.y) / 1.5f;
    // Clamp X
    position.x = std::max(halfWidth, std::min(position.x, worldSize.x - halfWidth));
    // Clamp Y
    position.y = std::max(halfHeight, std::min(position.y, worldSize.y - halfHeight));
    view.setCenter(position);
}
void Camera::toOrigin(sf::RenderWindow& window){
    window.setView(defaultView);
}
void Camera::update(sf::RenderWindow& window) {
    view.setCenter(entity->getPosition());
    clamp(); // Clamp after moving the camera
    window.setView(view);
}