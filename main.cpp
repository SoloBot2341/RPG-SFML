#include "Game.hpp"
#include "StateMachine.hpp"
#include <filesystem>

int main() {
    std::cout << std::filesystem::current_path() << '\n';
    StateMachine machine;
    Game game(700, 700, "World Of Mantasia", &machine);
    game.update();
    return 0;
}
