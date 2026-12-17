#ifndef SaveFileLoader_HPP
#define SaveFileLoader_HPP

#include "pch.hpp"
#include "player.hpp"
#include "ImageLoader.hpp"
#include "utilities.hpp"
#include "json-develop/single_include/nlohmann/json.hpp" 
using json = nlohmann::json;
class SaveFile
{
private:
    std::ifstream inputFile;
    std::string inputString;
    nlohmann::json jsonData;
public:
    SaveFile();
    SaveFile(const std::string& filePath);
    Player* loadPlayer();
    Stats parsePlayerStats() const;
    std::string parseLocation() const;
    std::string formatStats(const std::vector<std::pair<int, int>>& stats) const;
    std::pair<int, int> parsePlayerPos() const;
    void savePlayerPos(int x, int y);
};

#endif