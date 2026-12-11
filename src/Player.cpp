#include "Player.hpp"

#include <algorithm>

Player::Player(sf::Vector2f startPosition, sf::FloatRect bounds)
    : shape_(kRadius), bounds_(bounds)
{
    shape_.setFillColor(sf::Color::Green);
    shape_.setOrigin({kRadius, kRadius});
    shape_.setPosition(startPosition);
    clampToBounds();
}

Player::Player(sf::Vector2f startPosition, sf::FloatRect bounds, sf::Color color)
    : shape_(kRadius), bounds_(bounds)
{
    shape_.setFillColor(color);
    shape_.setOrigin({kRadius, kRadius});
    shape_.setPosition(startPosition);
    clampToBounds();
}



void Player::draw(sf::RenderTarget& target) const
{
    target.draw(shape_);
}

sf::Vector2f Player::getPosition() const
{
    return shape_.getPosition();
}

void Player::update(const PlayerInput& input, float dt) {
    const float speed = input.sprint ? kSpeed * kSprintMultiplier : kSpeed;
    shape_.move(input.move * speed * dt);
    clampToBounds();
}

void Player::clampToBounds()
{
    const sf::Vector2f min = bounds_.position + sf::Vector2f{kRadius, kRadius};
    const sf::Vector2f max = bounds_.position + bounds_.size - sf::Vector2f{kRadius, kRadius};

    const sf::Vector2f p = shape_.getPosition();
    shape_.setPosition({std::clamp(p.x, min.x, max.x),
                        std::clamp(p.y, min.y, max.y)});
}