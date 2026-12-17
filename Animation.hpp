#ifndef ANIMATION_HPP
#define ANIMATION_HPP

#include "pch.cpp"

//frame definition
class Frame {
private:
    double speed;
    std::shared_ptr<sf::Texture> texture;
public:
    Frame();
    Frame(const std::string& imagePath, double speed);
    Frame(sf::Texture& texture, double speed);
    double getSpeed() const { return speed; }
    void setSpeed(double speed);
    sf::Texture& getTexture() const;
};

//collection of frames
class Animation
{
private:
    std::vector<Frame> frames;
    bool isPaused;
    int currentFrameIndex;
    Frame currentFrame;
    double currentTime;
    std::shared_ptr<sf::Sprite> sprite;
public:
    Animation();
    Animation(const std::vector<Frame>& f);
    void addFrame(const Frame& frame);
    void pause();
    void animate();
    bool timer();
    void update(sf::RenderWindow& window);
    void setPosition(sf::Vector2f pos);
    int getSize(){return frames.size();}
    Frame& getFrame(int index);
    sf::Sprite& getSprite();
    Frame& getCurrentFrame();
    std::vector<Frame>& getFrames();
    bool operator==(const Animation& other);
};

#endif