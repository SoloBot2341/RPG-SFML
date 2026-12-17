#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "Animation.hpp"
#include "ImageLoader.hpp"
enum DYNAMIC_OBJECTS{PRESENT};
enum STATIC_OBJECTS{TREE};
class Object {
public:
    virtual void update(sf::RenderWindow& window) = 0;
    virtual void setPosition(float x, float y) = 0;
    virtual sf::Vector2f getPosition() = 0;
    virtual sf::Sprite& getSprite()=0;
    short id;
    bool isDynamic(const Object& obj);
    virtual ~Object() = default;
};
class DynamicObject : public Object
{
private:
    std::shared_ptr<Animation> animation;
public:
    DynamicObject();
    DynamicObject(const std::vector<Frame>& frames, short id);
    void update(sf::RenderWindow& window) override;
    void setPosition(float x, float y){animation->setPosition({x, y});}
    sf::Vector2f getPosition(){return animation->getSprite().getPosition();}
    std::shared_ptr<Animation> getAnimation() const { return animation; }
    sf::Sprite& getSprite(){return animation->getSprite();}
    virtual void render(sf::RenderWindow& window)=0;
};
class StaticObject : public Object
{
private:
    ImageLoader image;
public:
    //StaticObject(const sf::Sprite& sprite, short id);
    StaticObject(const std::string& imagePath, short id);
    void update(sf::RenderWindow& window) override;
    void setPosition(float x, float y){image.getSprite().setPosition({x, y});}
    sf::Vector2f getPosition(){return image.getSprite().getPosition();}
    sf::Sprite& getSprite() { return image.sprite; }
};
#endif