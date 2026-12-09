#include "Game.hpp"

#include <optional>

namespace{

constexpr sf::Vector2u kWindowSize{800u, 600u};

constexpr float UPPER_DT = 10.f;

//main.cpp의 readMoveDirection() 을 그대로 옮김.

struct KeyBindings {
    sf::Keyboard::Key up, down, left, right; 
}; //키 입력은 Game이 책임짐

sf::Vector2f readMoveDirection(const KeyBindings& keys) {
    sf::Vector2f direction{0.f, 0.f};

    

    if (direction != sf::Vector2f{0.f, 0.f}) direction = direction.normalized();
    //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))  direction *= 2.f;
    return direction;
}
sf::Vector2f readFastDirection(const sf::Vector2f& direction) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
        return direction * 2.f;
    return direction;
}

} //end of namespace

Game::Game()
    :   window_(sf::VideoMode(kWindowSize), "Phase 2"),
        player_(sf::Vector2f(kWindowSize) / 2.f,
                sf::FloatRect({0.f, 0.f}, sf::Vector2f(kWindowSize)),
                sf::Color::Red
                )
{
    window_.setVerticalSyncEnabled(true);
}

void Game::run() {
    sf::Clock clock;
    while(window_.isOpen()){
        const float dt = std::min(clock.restart().asSeconds(), UPPER_DT);
        
        processEvent();
        update(dt);
        render();
    }
}

void Game::processEvent() {
    while(const std::optional event = window_.pollEvent()) {
        if(event->is<sf::Event::Closed>()) { //닫기 이벤트
            window_.close();
        } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) { 
            if(keyPressed->code == sf::Keyboard::Key::Escape) {
                window_.close();
            }
        }
    }
}

void Game::update(float dt) {
    const sf::Vector2f direction = readFastDirection(readMoveDirection());
    player_.update(direction, dt);
}

void Game::render() {
    window_.clear(sf::Color::Black);
    player_.draw(window_);
    window_.display();
}