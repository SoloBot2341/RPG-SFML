#include "Editor.hpp"

MapEditor::MapEditor() : instructions(font){
    loader = new MapLoader("../assets/map.txt", "../assets/mobs.txt", "../assets/objects.txt");
}

void MapEditor::update() {
    // Update logic for the map editor
}