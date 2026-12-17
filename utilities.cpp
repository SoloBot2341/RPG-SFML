#include "utilities.hpp"

std::vector<std::vector<sf::Sprite>> Utilities::treeSprites = Utilities::makeSprites(55, 60, 3, 8, "assets/Trees.png");
std::vector<StateAnimations> Utilities::ENTITY_ANIMATION_VECTOR = {};
std::unordered_map<std::string, Button> Utilities::menuImageBook = {
    {"Play", Button("assets/menuImages/playButton.png")},
    {"GameSlots", Button("assets/menuImages/gameSlotsButton.png")},
    {"Settings", Button("assets/menuImages/settingsButton.png")},
    {"Menu", Button("assets/menuImages/menuScreen.png")}
};
Utilities::Utilities(){
    if (ENTITY_ANIMATION_VECTOR.empty()){
        ENTITY_ANIMATION_VECTOR.resize(100);
        setEntityAnimations();
    }
}
std::string Utilities::stringFile(std::ifstream& inputFile){
    std::stringstream buffer;
    buffer << inputFile.rdbuf();
    inputFile.close();
    return buffer.str();
}
std::vector<std::vector<sf::Texture>> Utilities::extractTextures(int width,int height,int rows,int cols,const std::string& filePath){
    sf::Texture sheetTexture;
    sheetTexture.loadFromFile(filePath);
    sf::Image sheetImage = sheetTexture.copyToImage();
    std::vector<std::vector<sf::Texture>> textures(rows,std::vector<sf::Texture>(cols));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            sf::IntRect rect({j * width, i * height},{width, height});
            sf::Texture texture;
            texture.loadFromImage(sheetImage, false, rect);
            textures[i][j] = std::move(texture);
        }
    }
    return textures;
}
std::vector<std::vector<sf::Sprite>> Utilities::makeSprites(int width, int height, int rows, int cols, const std::string& filePath) {
    std::vector<std::vector<sf::Texture>> textures = extractTextures(width, height, rows, cols, filePath);
    std::vector<std::vector<sf::Sprite>> sprites(rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            sprites[i].emplace_back(textures[i][j]);
        }
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            sprites[i][j].setTexture(textures[i][j]);
        }
    }
    return sprites;
}
void Utilities::setEntityAnimations(){
    ENTITY_ANIMATION_VECTOR[PLAYER] = loadEntitySprites(32, 32, "assets/DenoSprites/mc.png", 4, 3);
    ENTITY_ANIMATION_VECTOR[GALE] =  loadEntitySprites(32, 32, "assets/GaleSpriteSheet.png", 4, 3);
    ENTITY_ANIMATION_VECTOR[SHARLE] =  loadEntitySprites(32, 32, "assets/Sharle.png", 4, 3);
}
bool Utilities::inRange(const sf::Vector2f& a, const sf::Vector2f& b, float maxDistance){
    float x = a.x - b.x;
    float y = a.y - b.y;
    if ((x * x + y * y) >= maxDistance * maxDistance){
        return true;
    }
    return false;
}
int Utilities::getRandomNumber(int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(min, max);
    return distr(gen);
}
StateAnimations Utilities::loadEntitySprites(int width, int height, const std::string& filePath, int rows, int cols){
    std::vector<std::vector<sf::Texture>> textures = extractTextures(width, height, rows, cols, filePath);
    StateAnimations result;
    result[idleS] = std::make_unique<Animation>(std::vector<Frame>{{textures[0][0], 0.0}});
    result[idleE] = std::make_unique<Animation>(std::vector<Frame>{{textures[1][0], 0.0}});
    result[idleW] = std::make_unique<Animation>(std::vector<Frame>{{textures[2][0], 0.0}});
    result[idleN] = std::make_unique<Animation>(std::vector<Frame>{{textures[3][0], 0.0}});
    for (int i = 0; i < rows; ++i) {
        std::vector<Frame> frames;
        for (int j = 0; j < cols; ++j) {
            frames.push_back({textures[i][j], 0.4});
        }
        result[i] = std::make_unique<Animation>(frames);
    }
    return result;
}