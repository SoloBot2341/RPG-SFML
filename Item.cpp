#include "Item.hpp"
#include "Entity.hpp"

Item::Item(bool canEquip, const std::string& name, const std::string& desc, const std::string& imagePath) : image(ImageLoader(imagePath)), canEquip(canEquip) {
    setName(name), setDescription(desc);
}
// Weapon class constructor
Weapon::Weapon() : Item(true, "", "", "") {
}

// Sword class constructor
Sword::Sword(const std::string& imagePath) : Weapon() {                                                           
    setImage(imagePath);
}

PresentBox::PresentBox(const std::vector<Frame>& frames, std::unique_ptr<Item> item)
    : DynamicObject(frames, 0), item(std::move(item)) {
        this->isOpen = false;
}
                                                             
void PresentBox::render(sf::RenderWindow& window){
    getAnimation()->update(window);
}
/*void PresentBox::open(Inventory* inv, KeyBoard& keyboard){
    
}*/