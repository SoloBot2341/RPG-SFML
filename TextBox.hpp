#ifndef TextBox_HPP
#define TextBox_HPP

#include "ImageLoader.hpp"

class TextBox
{
private:
    sf::Font font;
    sf::Text text;
    sf::Text label;
    ImageLoader image;
    sf::Sprite textBoxSprite;
public:
    TextBox();
    TextBox(const std::string& fontPath);
    void update(sf::RenderWindow& window, const std::string& message, const std::string& label);
    void setTextBoxImage(const std::string& filePath);
    sf::Text& getText() { return text; }
    void setTextBoxSpritePosition(sf::Vector2f vec) {textBoxSprite.setPosition(vec);}
    void renderMessage(sf::RenderWindow& window, const std::string& message);
    void renderLabel(sf::RenderWindow& window, const std::string& label);
    void setLabelPosition(sf::Vector2f pos) {label.setPosition(pos);}
    void setTextPosition(sf::Vector2f pos) {text.setPosition(pos);}
    void quickMessage(sf::RenderWindow& window, const std::string& text);
    sf::Font& getFont() {return font;}
    sf::Sprite& getTextBoxSprite() {return textBoxSprite;}
};

#endif