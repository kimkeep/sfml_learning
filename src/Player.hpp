#pragma once

#include <SFML/Graphics.hpp>

struct PlayerInput{
    sf::Vector2f move{0.f, 0.f};
    bool sprint = false;
};

class Player {
public:
    //Constructor -> invariant
    Player(sf::Vector2f startPosition, sf::FloatRect bounds);
    Player(sf::Vector2f startPosition, sf::FloatRect bounds, sf::Color color);

    // precondition: Move Input의 길이 <= 1 (정규화는 입력을 만드는 쪽에서 책임)
    // PostCondition: Invariant 유지
    void update(const PlayerInput& input, float dt);
    void draw(sf::RenderTarget& target) const; //그리기만 하므로 변수 변경 X
    
    sf::Vector2f getPosition() const;
private:
    void clampToBounds();

    static constexpr float kRadius  = 30.f;
    static constexpr float kSpeed   = 300.f;
    static constexpr float kSprintMultiplier = 2.f;
    sf::CircleShape shape_;
    sf::FloatRect   bounds_;
};