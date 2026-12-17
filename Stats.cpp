#include "Stats.hpp"

Stats::Stats() = default;
Stats::Stats(const std::vector<std::pair<int,int>>& s){
    if (11 != s.size()){
        std::cout << "Invalid vector size. Must be size 11.\n";
    }
    for (int i = 0; i < 11; ++i){
        stats.push_back(s[i]);
    }
    hp = s[0];atk=s[1];matk=s[2];def=s[3];mdef=s[4];spd=s[5];crit=s[6];
    cdmg=s[7];arc=s[8];prc=s[9];mprc=s[10];
}

std::string Stats::display() const {
    std::string result = "";
    std::string types[11] = {"hp", "atk", "matk", "def", "mdef", "spd", "crit", "cdmg", "arc", "prc", "mprc"};
    for (int i = 0; i < 11; ++i){
        result += types[i] + " : " +  std::to_string(stats[i].first) + "\n";
    }
    return result;
}