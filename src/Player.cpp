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

void Player::update(sf::Vector2f moveInput, float dt)
{
    shape_.move(moveInput * kSpeed * dt);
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

void Player::clampToBounds()
{
    shape_.setPosition({
        std::clamp(getPosition().x, kRadius, bounds_.size.x-kRadius),
        std::clamp(getPosition().y, kRadius, bounds_.size.y-kRadius)
    });
}