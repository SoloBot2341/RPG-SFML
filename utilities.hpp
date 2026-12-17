#ifndef UTILS_HPP
#define UTILS_HPP

#include "pch.hpp"
#include "ImageLoader.hpp"
#include "Animation.hpp"
#include "Button.hpp"

using StateAnimations = std::array<std::unique_ptr<Animation>,8>;
enum Entities{PLAYER, GALE, SHARLE};
enum EntityActions{runS, runE, runW, runN, idleS, idleE, idleW, idleN};
class Utilities
{
private:
public:
    Utilities();
    static std::vector<StateAnimations> ENTITY_ANIMATION_VECTOR;
    static std::vector<std::vector<sf::Sprite>> treeSprites;
    static std::unordered_map<std::string, Button> menuImageBook;
    static std::vector<std::vector<sf::Texture>> extractTextures(int width, int height, int rows, int cols, const std::string& filePath);
    static std::vector<std::vector<sf::Sprite>> makeSprites(int width, int height, int rows, int cols, const std::string& filePath);
    static StateAnimations loadEntitySprites(int width, int height, const std::string& filePath, int rows, int cols);
    static void setEntityAnimations();
    static std::string stringFile(std::ifstream& inputFile);
    static bool inRange(const sf::Vector2f& a, const sf::Vector2f& b, float c);
    int getRandomNumber(int min, int max);
};
#endif