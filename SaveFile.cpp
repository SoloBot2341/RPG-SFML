#include "SaveFile.hpp"

SaveFile::SaveFile() = default;
SaveFile::SaveFile(const std::string& filePath) {
    std::ifstream inputFile(filePath);
    std::stringstream buffer;
    buffer << inputFile.rdbuf();
    inputString = buffer.str();
    jsonData = json::parse(inputString);
}
Stats SaveFile::parsePlayerStats() const {
    std::vector<std::pair<int, int>> stats;
    for (const auto& item : jsonData["STATS"]) {
        stats.emplace_back(item[0], item[1]);
    }
    return stats;
}
std::string SaveFile::formatStats(const std::vector<std::pair<int, int>>& stats) const {
    json j;
    j["STATS"] = json::array();
    for (const auto& pair : stats) {
        j["STATS"].push_back({pair.first, pair.second});
    }
    return j.dump(4); // Pretty print with 4 spaces indentation
}

std::pair<int, int> SaveFile::parsePlayerPos() const {
    return {jsonData["POSITION"][0], jsonData["POSITION"][1]};
}
void SaveFile::savePlayerPos(int x, int y) {
    jsonData["POSITION"] = {x, y};
    std::ofstream outFile("assets/save.json");
    outFile << jsonData.dump(4); // Pretty print with 4 spaces indentation
}
Player* SaveFile::loadPlayer(){
    std::pair<float, float> pos = parsePlayerPos();
    Player* player = new Player(Utilities::ENTITY_ANIMATION_VECTOR[PLAYER]);
    player->setPosition({float(pos.first), float(pos.second)});
    player->setStats(parsePlayerStats());
    player->location = parseLocation();
    return player;
}
std::string SaveFile::parseLocation() const {
    return jsonData["LOCATION"];
}