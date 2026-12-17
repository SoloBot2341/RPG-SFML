#include "Animation.hpp"
Frame::Frame() = default;
Frame::Frame(const std::string& imagePath, double speed) {
    setSpeed(speed);
    texture = std::make_shared<sf::Texture>();
    if (!texture->loadFromFile(imagePath)) {
        std::cerr << "Error loading texture: " << imagePath << "\n";
    }
}
Frame::Frame(sf::Texture& texture, double speed){
    setSpeed(speed);
    this->texture = std::make_shared<sf::Texture>(texture);
}
//set the frame rate. Range between 0 and 1.
void Frame::setSpeed(double value) {
    if (value < 0.0f || value > 1.0f) {
        throw std::out_of_range("Frame speed value must be between 0 and 1.");
    }
    speed = value;
}
//returns the texture.
sf::Texture& Frame::getTexture() const {
    return *texture;
}
Animation::Animation(){
    currentFrameIndex = 0;
    currentTime = 0.0;
    isPaused = false;
}
Animation::Animation(const std::vector<Frame>& frames){
    this->frames = frames;
    currentFrame = frames[0];
    currentFrameIndex = 0;
    currentTime = 0.0;
    sprite = std::make_shared<sf::Sprite>(currentFrame.getTexture());
    isPaused = false;
}
//Will pause the update function. No function in update will be executed.
void Animation::pause(){
    isPaused = !isPaused;
}
//adds a frame.
void Animation::addFrame(const Frame& frame){
    frames.push_back(frame);
}
//Time based on the frame rate of the current frame.
bool Animation::timer(){
    currentTime += currentFrame.getSpeed();
    if (currentTime >= 1.0){
        currentTime = 0;
        return true;
    }
    return false;
}
//increments the fps timer an updates the current frame.
void Animation::animate(){
    int prev = currentFrameIndex;
    currentFrameIndex += timer();
    if (currentFrameIndex >= getSize()){
        currentFrameIndex = 0;
    }
    if (prev != currentFrameIndex){
        currentFrame = frames[currentFrameIndex];
        sprite->setTexture(currentFrame.getTexture());
    }
}
void Animation::setPosition(sf::Vector2f pos){
    if (sprite == nullptr){
        std::cout << "sprite is null ptr\n";
        exit(-1);
    }
    sprite->setPosition(pos);
}
Frame& Animation::getFrame(int index){return frames[index];}
std::vector<Frame>& Animation::getFrames(){return frames;}
Frame& Animation::getCurrentFrame(){return frames[currentFrameIndex];}
sf::Sprite& Animation::getSprite(){return *sprite;}
bool Animation::operator==(const Animation& other){
    if (other.frames.size() != this->frames.size())return false;
    for (size_t i = 0; i < frames.size(); ++i){
        if (&frames[i] != &other.frames[i])return false;
    }
    return true;
}
//updates the frames.
void Animation::update(sf::RenderWindow& window){
    if(isPaused){
        return;
    }
    animate();
    window.draw(*sprite);
}