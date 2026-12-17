#ifndef STATS_HPP
#define STATS_HPP
#include "pch.cpp"
class Stats
{
public:
    std::vector<std::pair<int, int>> stats;
    std::pair<int,int> hp; // health stats.first = max, stats.second = current
    std::pair<int,int> atk; // physical attack  stats.first = max, stats.second = current
    std::pair<int,int> matk; // magic attack  stats.first = max, stats.second = current
    std::pair<int,int> def; // physical def stats.first = max, stats.second = current
    std::pair<int,int> mdef; // magic def stats.first = max, stats.second = current
    std::pair<int,int> spd; // speed stats.first = max, stats.second = current
    std::pair<int,int> crit; // crit rate stats.first = max, stats.second = current
    std::pair<int,int> cdmg; // critical damage stats.first = max, stats.second = current
    std::pair<int,int> arc; // arcane stats.first = max, stats.second = current
    std::pair<int,int> prc; // physical pierce stats.first = max, stats.second = current
    std::pair<int,int> mprc; // magical pierce stats.first = max, stats.second = current
    Stats();
    //hp, atk, matk, def, mdef, spd, crit, cdmg, arc, prc, mprc
    Stats(const std::vector<std::pair<int,int>>& stats);
    std::string display() const; 
};
#endif