#include "NpcLoader.hpp"

NpcLoader::NpcLoader(const std::string& scriptPath){
    L = luaL_newstate();
    luaL_openlibs(L);
    if (luaL_dofile(L, scriptPath.c_str()) != LUA_OK)
    {
        std::cerr << "Error: " << lua_tostring(L, -1) << std::endl;
        lua_close(L);
        L = nullptr;
    }
}
NpcLoader::~NpcLoader(){
    if (L){
        lua_close(L);
    }
}
sf::Vector2f NpcLoader::parsePosition(Entities entityIndex){
    if (L == nullptr){
        return sf::Vector2f(0.0f, 0.0f);
    }
    lua_getglobal(L, "NPCS");            // Get NPCS table
    lua_pushnumber(L, entityIndex);      // Push entityIndex (e.g., 1 for GALE)
    lua_gettable(L, -2);                 // Get NPCS[entityIndex]
    lua_getfield(L, -1, "positions");    // Get positions table
    lua_pushnumber(L, entityIndex);      // Push entityIndex
    lua_gettable(L, -2);                 // Get positions[entityIndex]
    if (lua_istable(L, -1))
    {
        lua_rawgeti(L, -1, 1);
        float x = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        lua_rawgeti(L, -1, 2);
        float y = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        lua_pop(L, 3); // Clean up NPCS, NPCS[entityIndex], positions
        return sf::Vector2f(x, y);
    }
    lua_pop(L, 3); // Clean up NPCS, NPCS[entityIndex], positions
    return sf::Vector2f(0.0f, 0.0f);
}
std::vector<std::string> NpcLoader::parseDialogue(Entities entityIndex){
    std::vector<std::string> dialogues;
    if (!L){
        return dialogues;
    }
    lua_getglobal(L, "NPCS");            // Get NPCS table
    lua_pushnumber(L, entityIndex);      // Push entityIndex (e.g., 1 for GALE)
    lua_gettable(L, -2);                 // Get NPCS[entityIndex]
    lua_getfield(L, -1, "dialogues");    // Get dialogues table
    lua_pushnumber(L, entityIndex);      
    lua_gettable(L, -2);
    if (lua_istable(L, -1)){
        lua_pushnil(L); // Push nil for iteration
        while (lua_next(L, -2) != 0){
            if (lua_isstring(L, -1)){
                dialogues.push_back(lua_tostring(L, -1));
            }
            lua_pop(L, 1); // Remove value, keep key for next iteration
        }
    }
    lua_pop(L, 3); // Clean up NPCS, NPCS[entityIndex], dialogues
    return dialogues;
}