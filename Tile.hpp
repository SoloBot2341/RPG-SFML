#ifndef TILE_HPP
#define TILE_HPP
#include "Animation.hpp"

enum TILES{GRASS, DIRT, WATER};
using vecS = const std::vector<std::string>;
using vecD = const std::vector<double>;
using vecP = const std::vector<std::pair<int, int>>;
class Tile
{
private:
    std::shared_ptr<Animation> animation;
public:
    TILES id;
    Tile(vecS& fileNames, vecD& speeds, TILES id);
    void update(sf::RenderWindow& window);
    std::shared_ptr<Animation> getAnimation();
    sf::Sprite* collision(const sf::Sprite& sprite) const;
};

#endif