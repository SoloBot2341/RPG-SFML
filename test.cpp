#include <SFML/Graphics.hpp>
#include <cmath> 

enum Direction {
    NORTH,
    NORTH_EAST,
    EAST,
    SOUTH_EAST,
    SOUTH,
    SOUTH_WEST,
    WEST,
    NORTH_WEST
};

class Player {
private:
    sf::Texture texture;
    sf::Sprite sprite;

    Direction direction = SOUTH;

    int frame = 0;
    int columns = 4;
    int rows = 8;

    float frameTime = 0.12f;
    float timer = 0.f;
    float speed = 180.f;

    sf::Vector2i frameSize;

public:
    Player(const std::string& texturePath)
    : sprite(texture) {

        if (!texture.loadFromFile(texturePath)) {
            throw std::runtime_error("Failed to load sprite sheet");
        }

        frameSize = {
            static_cast<int>(texture.getSize().x) / columns,
            static_cast<int>(texture.getSize().y) / rows
        };

        sprite.setTexture(texture, true);

        updateTextureRect();

        sprite.setPosition({300.f, 300.f});
    }

    void updateTextureRect() {
        sprite.setTextureRect(sf::IntRect(
            {
                frame * frameSize.x,
                static_cast<int>(direction) * frameSize.y
            },
            frameSize
        ));
    }

    void update(float dt) {
        sf::Vector2f movement(0.f, 0.f);

        bool up =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);

        bool down =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);

        bool left =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);

        bool right =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);

        if (up)
            movement.y -= 1.f;

        if (down)
            movement.y += 1.f;

        if (left)
            movement.x -= 1.f;

        if (right)
            movement.x += 1.f;


        if (movement.x != 0.f || movement.y != 0.f) {

            if (up && right)
                direction = NORTH_EAST;

            else if (down && right)
                direction = SOUTH_EAST;

            else if (down && left)
                direction = SOUTH_WEST;

            else if (up && left)
                direction = NORTH_WEST;

            else if (up)
                direction = NORTH;

            else if (right)
                direction = EAST;

            else if (down)
                direction = SOUTH;

            else if (left)
                direction = WEST;


            float length = std::sqrt(
                movement.x * movement.x +
                movement.y * movement.y
            );

            movement /= length;

            sprite.move(movement * speed * dt);


            timer += dt;

            if (timer >= frameTime) {
                timer = 0.f;

                frame++;

                if (frame >= columns)
                    frame = 0;

                updateTextureRect();
            }
        }
        else {
            frame = 0;
            timer = 0.f;

            updateTextureRect();
        }
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }
};

int main() {

    sf::RenderWindow window(
        sf::VideoMode({800, 600}),
        "8 Direction Sprite"
    );

    window.setFramerateLimit(120);

    Player player("assets/hero.png");

    sf::Clock clock;

    while (window.isOpen()) {

        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds();

        player.update(dt);

        window.clear();

        player.draw(window);

        window.display();
    }
}