#pragma once
#ifndef LuaReader_HPP
#define LuaReader_HPP

#include "pch.hpp"

class LuaReader {
public:
    LuaReader();
    LuaReader(const std::string& script);
    ~LuaReader();
    bool loadScript(const std::string& script);
    double getNumberField(const std::string& field);
    sf::Vector2f getTableField(const std::string& field);
    std::vector<double> getVectorField(const std::string& field);
    bool TableError();
private:
    lua_State* L;
};

#endif // LuaReader_HPP
