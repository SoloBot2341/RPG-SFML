#include "ImageLoader.hpp"

ImageLoader::ImageLoader(const std::string& imagePath) : imagePath(imagePath), sprite(texture) {
    if (!imagePath.empty()) {
        if (!texture.loadFromFile(imagePath))
            std::cerr << "Error loading texture: " << imagePath << "\n";
    }
    sprite = sf::Sprite(texture);
}

ImageLoader::ImageLoader(const ImageLoader& other): imagePath(other.imagePath), sprite(texture) {
    if (!imagePath.empty()) {
        if (!texture.loadFromFile(imagePath))
            std::cerr << "Error loading texture: " << imagePath << "\n";
    }
    sprite = sf::Sprite(texture);
    sprite.setPosition(other.sprite.getPosition());
    sprite.setRotation(other.sprite.getRotation());
    sprite.setScale(other.sprite.getScale());
    sprite.setColor(other.sprite.getColor());
}

ImageLoader& ImageLoader::operator=(const ImageLoader& other) {

    if (this != &other) {

        imagePath = other.imagePath;

        if (!imagePath.empty()) {
            if (!texture.loadFromFile(imagePath))
                std::cerr << "Error loading texture: " << imagePath << "\n";
        }

        sprite.setTexture(texture);
        sprite.setPosition(other.sprite.getPosition());
        sprite.setRotation(other.sprite.getRotation());
        sprite.setScale(other.sprite.getScale());
        sprite.setColor(other.sprite.getColor());
    }

    return *this;
}

sf::Sprite& ImageLoader::getSprite() {
    return sprite;
}