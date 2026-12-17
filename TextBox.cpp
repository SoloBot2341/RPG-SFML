#include "TextBox.hpp"

TextBox::TextBox(const std::string& fontPath): text(font),label(font), textBoxSprite(image.getSprite()), image("") {
    if (!font.openFromFile(fontPath)) {
        std::cout << "Could not find font\n";
        return;
    }
}
TextBox::TextBox(): text(font),label(font),textBoxSprite(image.getSprite()), image(ImageLoader("assets/textBubble.png")){
    if (!font.openFromFile("assets/font.ttf")) {
        std::cout << "Could not find font\n";
        return;
    }
}
void TextBox::setTextBoxImage(const std::string& filePath){
    image = ImageLoader(filePath);
    textBoxSprite = image.getSprite();
}
void TextBox::renderLabel(sf::RenderWindow& window, const std::string& name){
    label.setString(name);
    window.draw(label);
}
void TextBox::renderMessage(sf::RenderWindow& window, const std::string& message){
    sf::Vector2f textPos = text.getPosition();
    float x = textPos.x;
    float y = textPos.y;
    const float lineHeight = 15.0f; 
    const float maxWidth = textBoxSprite.getGlobalBounds().size.x;
    std::string currentLine;
    for (size_t i = 0; i < message.size(); ++i){
        currentLine += message[i];
        text.setString(currentLine);
       float lineWidth = text.getLocalBounds().size.x;
        if (lineWidth >= maxWidth) {
            text.setPosition({x, y});
            window.draw(text);
            y += lineHeight;
            currentLine.clear();
        }
    }
    if (!currentLine.empty()) {
        text.setString(currentLine);
        text.setPosition({x, y});
        window.draw(text);
    }
    text.setPosition(textPos);
}
void TextBox::quickMessage(sf::RenderWindow& window, const std::string& text){
    renderMessage(window, text);
}
void TextBox::update(sf::RenderWindow& window, const std::string& message, const std::string& labelName) {
    window.draw(textBoxSprite);
    renderMessage(window, message);
    renderLabel(window, labelName);
}