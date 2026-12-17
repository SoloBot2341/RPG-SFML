#include "../utilities.hpp"
#include "../StateMachine.hpp"
#include "../MapLoader.hpp"



class MapEditor : public StateMachine{
public:
    sf::RenderWindow* window;
    MapEditor();
    void update();
    void handleInput(sf::RenderWindow& window); 
    void saveMap();
    void loadMap();
    void drawGrid();
    std::vector<std::vector<int>> mapData; // 2D vector to hold tile types
    const int tileSize = 32; // Size of each tile in pixels
    const int mapWidth = 20; // Number of tiles horizontally
    const int mapHeight = 15; // Number of tiles vertically
    int selectedTile = 0; // Currently selected tile type
    sf::Font font;
    sf::Text instructions;
    MapLoader* loader;
};
