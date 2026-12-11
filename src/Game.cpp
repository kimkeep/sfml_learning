#include "Game.hpp"

#include <optional>

namespace{

constexpr sf::Vector2u kWindowSize{800u, 600u};

constexpr float kMaxFrameTime = 0.1f;

struct KeyBindings {
    sf::Keyboard::Key up, down, left, right, sprint;
};

constexpr KeyBindings kPlayer1Keys{ sf::Keyboard::Key::W,
                                    sf::Keyboard::Key::S,
                                    sf::Keyboard::Key::A,
                                    sf::Keyboard::Key::D,
                                    sf::Keyboard::Key::LShift};

constexpr KeyBindings kPlayer2Keys{ sf::Keyboard::Key::Up,
                                    sf::Keyboard::Key::Down,
                                    sf::Keyboard::Key::Left,
                                    sf::Keyboard::Key::Right,
                                    sf::Keyboard::Key::RShift};


sf::Vector2f readMoveDirection(const KeyBindings& keys) {
    sf::Vector2f direction{0.f, 0.f};

    if (sf::Keyboard::isKeyPressed(keys.left))  direction.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(keys.right)) direction.x += 1.f;
    if (sf::Keyboard::isKeyPressed(keys.up))    direction.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(keys.down))  direction.y += 1.f;
    if (direction != sf::Vector2f{0.f, 0.f})    direction = direction.normalized();

    return direction;
}

PlayerInput readInput(const KeyBindings& keys, bool hasFocus) {
    if (!hasFocus)
        return {};
    return {readMoveDirection(keys), sf::Keyboard::isKeyPressed(keys.sprint)};
}

const sf::FloatRect kArena({0.f, 0.f}, sf::Vector2f(kWindowSize));

} //end of namespace

Game::Game()
    :   window_(sf::VideoMode(kWindowSize), "Phase 2"),
        player1({kWindowSize.x * 1.f / 3.f, kWindowSize.y / 2.f}, kArena, sf::Color::Green),
        player2({kWindowSize.x * 1.f / 3.f, kWindowSize.y / 2.f}, kArena, sf::Color::Red)
{
    window_.setVerticalSyncEnabled(true);
}

void Game::run() {
    sf::Clock clock;
    while(window_.isOpen()){
        const float dt = std::min(clock.restart().asSeconds(), kMaxFrameTime);
        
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
    const bool focus = window_.hasFocus();
    player1.update(readInput(kPlayer1Keys, focus), dt);
    player2.update(readInput(kPlayer2Keys, focus), dt);
}

void Game::render() {
    window_.clear(sf::Color::Black);
    player1.draw(window_);
    player2.draw(window_);
    window_.display();
}