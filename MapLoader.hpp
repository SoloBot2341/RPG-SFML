#ifndef MAPLOADER_HPP
#define MAPLOADER_HPP

#include <sstream>
#include <fstream>
#include "Tile.hpp"
#include "Item.hpp"
#include "Mob.hpp"
#include "Player.hpp"

using str = const std::string;
class MapLoader
{
private:
    std::string tileMap;
    std::ifstream tileFile;
    std::ifstream objFile;
    std::ifstream mobFile;
    std::vector<Tile> tiles;
    std::vector<std::shared_ptr<Object>> objects;
    std::vector<std::shared_ptr<Mob>> mobs;
public:
    MapLoader(str mapName, str mobMap, str objMap);
    void loadTilesHelper(const char ch);
    void loadObjectHelper(const char ch);
    void loadTiles();
    void loadMobs(Entity* player);
    void loadObjects();
    void PREVIEW(sf::RenderWindow& window);
    std::vector<std::shared_ptr<Mob>>& getMobs(){return mobs;}
    void drawMap(sf::RenderWindow& window, Player* player);
    std::vector<std::shared_ptr<Object>>& getObjs(){return objects;}
    std::vector<Tile>& getTiles(){return tiles;}
    Tile makeTile(vecS& imagePaths, vecD& speeds, TILES id) const;
    ~MapLoader(){
        if (tileFile.is_open())
            tileFile.close();
        if (objFile.is_open())
            objFile.close();
    }
};
#endif