#include "MapLoader.hpp"
#include "utilities.hpp"
#include "GameMobs/RollieTik.hpp"
#include "Player.hpp"

MapLoader::MapLoader(str mapName, str mobMap, str objMap){
    tileFile = std::ifstream(mapName);
    tileMap = Utilities::stringFile(tileFile);
    objFile = std::ifstream(objMap);
    mobFile = std::ifstream(mobMap);
    loadTiles();
    loadObjects();
}
void MapLoader::loadTiles(){
    float x = -316, y = -316;
    const int tileSize = 32;
    for (const auto& ch : tileMap){
        if (ch == '\n'){
            y += tileSize;
            x = -316;
            continue;
        }
        if (ch >= '0' && ch <= '9'){
            loadTilesHelper(ch);
            tiles.back().getAnimation()->setPosition({x, y});
        }
        x += tileSize;
    }
}
void MapLoader::loadTilesHelper(const char ch){
    const std::string dir = "assets/";
    switch (ch){
        case('0'):
            tiles.push_back(
                makeTile(
                    {dir +"dirt.png"}, 
                    {0}, DIRT
                )
            );return;
        case('1'):
            tiles.push_back(
                makeTile(
                    {dir + "grass.png"},
                    {0}, GRASS
                )
            );return;
        case('2'):
            tiles.push_back(
                makeTile(
                    {dir + "water1.png", dir + "water2.png", dir + "water3.png"},
                    {0.2, 0.2, 0.2}, WATER
                )
            );return;
    }
}
Tile MapLoader::makeTile(vecS& imagePaths, vecD& speeds, TILES id) const {
    return Tile(imagePaths, speeds, id);
}
void MapLoader::loadObjectHelper(const char ch){
    switch(ch){
        case('0'):
            objects.push_back(std::make_shared<PresentBox>(
                std::vector<Frame>{{"assets/itemBox.png", 0.0}}, std::make_unique<Item>(false, "", "", "")
            ));break;
        case('1'):
            objects.push_back(std::make_shared<StaticObject>(
               "assets/trees/tile000.png", TREE
            ));break;
    }
}
void MapLoader::loadObjects() {
    std::string line;
    while (std::getline(objFile, line)) {
        std::istringstream ss(line);
        char delimiter;
        char type;
        int x, y;
        ss >> type >> delimiter >> x >> delimiter >> y;
        loadObjectHelper(type);
        objects.back()->setPosition(x, y);
    }
}
void MapLoader::loadMobs(Entity* player) {     
    std::string line;
    while (std::getline(mobFile, line)) {
        std::istringstream ss(line);
        char delimiter;
        int id; float x, y;
        ss >> id >> delimiter >> x >> delimiter >> y;
        if (id == 3){
            StateAnimations res = Utilities::loadEntitySprites(32, 32, "assets/rollieTikG.png", 4, 6);
            mobs.push_back(std::make_shared<RollieTik>(res, player));
            mobs.back()->setPosition({x, y});
        }
    }
}
void MapLoader::drawMap(sf::RenderWindow& window, Player* player){
    for (auto& tile : tiles){
        tile.update(window);
    }
    player->update(window);
    for (auto& mob : mobs){
        mob->update(window);
    }
    for (auto& obj : objects){
        obj->update(window);
    }
}
void MapLoader::PREVIEW(sf::RenderWindow& window){
        for (auto& tile : tiles){
        tile.update(window);
    }
    for (auto& mob : mobs){
        mob->update(window);
    }
    for (auto& obj : objects){
        obj->update(window);
    }
}