#include "Tile.hpp"

Tile::Tile(vecS& fileNames, vecD& speeds, TILES id){
    if (fileNames.size() != speeds.size()){
        std::cout << "Cannot initialize tile invalid sizes\n";
    }
    std::vector<Frame> frames;
    for (size_t i = 0; i < fileNames.size(); ++i){
        frames.push_back(Frame(fileNames[i], speeds[i]));
    }
    animation = std::make_shared<Animation>(frames);
    this->id = id;
};
void Tile::update(sf::RenderWindow& window){
    animation->update(window);
}
std::shared_ptr<Animation> Tile::getAnimation(){
    return animation;
}
//returns the pointer of the tile's sprite that has collided with a given sprite.
sf::Sprite* Tile::collision(const sf::Sprite& sprite) const {
    sf::Sprite tileSprite = animation->getSprite();
    if (tileSprite.getGlobalBounds().findIntersection(sprite.getGlobalBounds())) {
        return &animation->getSprite();
    }
    return nullptr;
}