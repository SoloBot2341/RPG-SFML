#ifndef Mouse_HPP
#define Mouse_HPP

#include "pch.hpp"
#include "ImageLoader.hpp"

class Mouse
{
private:
    ImageLoader image;
    sf::Sprite sprite;
public:
    Mouse(const std::string& textureFilePath);
    Mouse() = default;
    void positon();
    bool clickedRight();
    bool clickedLeft();
    bool clickedMiddle();
    sf::Sprite& getSprite();
    void update(sf::RenderWindow& window);
};

#endif