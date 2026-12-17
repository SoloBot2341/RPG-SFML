#include "LuaReader.hpp"

LuaReader::LuaReader() {
    L = luaL_newstate();
    luaL_openlibs(L);
}
LuaReader::LuaReader(const std::string& script){
    L = luaL_newstate();
    luaL_openlibs(L);
    loadScript(script);
}
LuaReader::~LuaReader() {
    lua_close(L);
}
bool LuaReader::loadScript(const std::string& script) {
    if (luaL_dofile(L, script.c_str()) != LUA_OK) {
        std::cerr << "Error loading Lua script: " << lua_tostring(L, -1) << std::endl;
        return false;
    }
    return true;
}
double LuaReader::getNumberField(const std::string& field) {
    lua_getglobal(L, "TABLE");
    if (!lua_istable(L, -1)) {
        std::cerr << "TABLE is not a table!" << std::endl;
        lua_pop(L, 1);
        return false;
    }

    lua_getfield(L, -1, field.c_str());
    if (!lua_isnumber(L, -1)) {
        std::cerr << "Field " << field << " is not a number!" << std::endl;
        lua_pop(L, 2);
        return false;
    }

    double value = lua_tonumber(L, -1);
    lua_pop(L, 2);
    return value;
}
sf::Vector2f LuaReader::getTableField(const std::string& field) {
    lua_getglobal(L, "TABLE");
    if (!lua_istable(L, -1)) {
        std::cerr << "TABLE is not a table!" << std::endl;
        lua_pop(L, 1);
        return {};
    }
    lua_getfield(L, -1, field.c_str());
    if (!lua_istable(L, -1)) {
        std::cerr << "Field " << field << " is not a table!" << std::endl;
        lua_pop(L, 2);
        return {};
    }
    lua_pushnil(L);
    std::vector<double> v;
    while (lua_next(L, -2)) {
        if (lua_isnumber(L, -1)) {
            v.push_back(lua_tonumber(L, -1));
        }
        lua_pop(L, 1);
    }
    lua_pop(L, 2);
    return  {float(v[0]), float(v[1])};
}
std::vector<double> LuaReader::getVectorField(const std::string& field) {
    lua_getglobal(L, "TABLE");
    if (!lua_istable(L, -1)) {
        std::cerr << "Could not get TABLE!" << std::endl;
        lua_pop(L, 1);
        return {};
    }
    lua_getfield(L, -1, field.c_str());
    if (!lua_istable(L, -1)) {
        std::cerr << "Field " << field << " is not a table!" << std::endl;
        lua_pop(L, 2);
        return {};
    }
    lua_pushnil(L);
    std::vector<double> v;
    while (lua_next(L, -2)) {
        if (lua_isnumber(L, -1)) {
            v.push_back(lua_tonumber(L, -1));
        }
        lua_pop(L, 1);
    }
    lua_pop(L, 2);
    return v;
}