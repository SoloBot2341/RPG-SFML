#ifndef ITEM_HPP
#define ITEM_HPP

#include "Stats.hpp"
#include "Animation.hpp"
#include "pch.hpp"
#include "Object.hpp"
#include "TextBox.hpp"
#include "Keyboard.hpp"

using AnimationBook = std::unordered_map<std::string, Animation>;

class Item
{
private:
    std::string description;
    ImageLoader image;
    std::string name;
    bool canEquip;
public:
    bool isEquipped;
    Item(bool canEquip, const std::string& name, const std::string& desc, const std::string& FilePath);
    void setImage(const std::string& imagePath){image = ImageLoader(imagePath);};
    std::string& getDescription(){return description;};
    void setDescription(const std::string& desc){description = desc;};
    void displayImage(sf::RenderWindow& window);
    void setName(const std::string& name){this->name = name;};
    std::string getName()const {return name;};
};

class Weapon : public Item
{
private:
    Stats stats;
public:
    Weapon();
    void setStats(Stats stats){this->stats = stats;};
    Stats& getStats(){return stats;};
};

class Sword : public Weapon
{
private:
public:
    Sword(const std::string& filePath);
};

class PresentBox : public DynamicObject
{
private:
    bool isOpen;
public:
    PresentBox(const std::vector<Frame>& frames, std::unique_ptr<Item> item);
    std::unique_ptr<Item> item;
    void render(sf::RenderWindow& window) override;
   // void open(Inventory* inv, KeyBoard& keyboard);
};  
#endif