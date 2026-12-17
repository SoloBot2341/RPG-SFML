#ifndef ImageLoader_HPP
#define ImageLoader_HPP
#include "pch.Hpp"

// Loads a texture given an image path.
class ImageLoader
{
public:
    std::string imagePath;
    sf::Texture texture;
    ImageLoader(const std::string& imageName);
    ImageLoader& operator=(const ImageLoader& other);
    ImageLoader(const ImageLoader& other);
    sf::Sprite sprite;
    //returns the sprite of the image. (Local)
    sf::Sprite& getSprite();
};

#endif