#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

int main() {
	sf::RenderWindow window(sf::VideoMode({200, 200}), "SFML Test");
	window.setFramerateLimit(60);

	sf::CircleShape shape(50.f);
	shape.setFillColor(sf::Color::Green);

	while(window.isOpen()) {
		while(const std::optional event = window.pollEvent()) {
			if(event->is<sf::Event::Closed>()) {
				window.close();
			}
			
			else if(const auto* key = event->getIf<sf::Event::KeyPressed>()) { //KeyPress Event
				if(key->code == sf::Keyboard::Key::Escape) {
					window.close();
				}
				if(key->code == sf::Keyboard::Key::Space) {
					const bool isGreen = (shape.getFillColor() == sf::Color::Green);
					shape.setFillColor(isGreen ? sf::Color::Red : sf::Color::Green);
				}
			}
			
			else if(const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) { //Mouse Event
				if(click->button == sf::Mouse::Button::Left) {
					const sf::Vector2f p = window.mapPixelToCoords(click->position);
					shape.setPosition(p - sf::Vector2f{50.f, 50.f});
					std::cout<<"click: "<<click->position.x<<", "<<click->position.y<<"\n";
				}
			}
		}
		window.clear();
		window.draw(shape);
		window.display();
	}
}