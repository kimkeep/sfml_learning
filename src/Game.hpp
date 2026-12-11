#pragma once

#include "Player.hpp"

#include <SFML/Graphics.hpp>

class Game
{
public:
    Game();
    void run();

private:
    void processEvent();
    void update(float dt);
    void render();

    sf::RenderWindow window_;
    Player player1, player2;
};