#include "RollieTik.hpp"
#include "../luaReader.hpp"

RollieTik::RollieTik(StateAnimations& stateAnimations, Entity* player)
    : Mob(stateAnimations, player) {
    LuaReader reader;
    reader.loadScript("variables.lua");
    auto stat = [&](const std::string& name){
        auto value = reader.getTableField(name);
        return std::pair<int, int>{value.x, value.y};
    };
    Entity::setStats(Stats({
        stat("RollieTikhp"),
        stat("RollieTikatk"),
        stat("RollieTikmatk"),
        stat("RollieTikdef"),
        stat("RollieTikmdef"),
        stat("RollieTikspd"),
        stat("RollieTikcrit"),
        stat("RollieTikcdmg"),
        stat("RollieTikarc"),
        stat("RollieTikprc"),
        stat("RollieTikmprc")
    }));
}