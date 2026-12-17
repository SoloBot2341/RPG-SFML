#ifndef NPC_LOADER
#define NPC_LOADER
#include "pch.hpp" // lua files in here, sfml files here
#include "utilities.hpp"

class NpcLoader
{
private:
    lua_State* L;
public:
    NpcLoader(const std::string& scriptPath);
    sf::Vector2f parsePosition(Entities entityIndex);
    std::vector<std::string> parseDialogue(Entities entityIndex);
    ~NpcLoader();
};

#endif