#ifndef Button_HPP
#define Button_HPP

#include <SFML/Graphics.hpp>
#include "ImageLoader.hpp"
#include "Mouse.hpp"

enum MouseButton {
    Right = 0,
    Left = 1,
    Middle = 2
};

class Button
{
    private:
        ImageLoader image;
    public:
        Button(const std::string& filePath);
        //right = 0, left = 1, middle = 2
        bool isClicked(Mouse& mouse, MouseButton side) const;
        //checks for collision with a sf::Sprite
        bool hasCollision(const sf::Sprite& sprite) const ;
        void setPosition(float x, float y);
        void draw(sf::RenderWindow& window);
        sf::Sprite& getSprite();
};
#endif