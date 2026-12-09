#include <SFML/Graphics.hpp>
#include <optional>


// 이름 없는 namespace: 이 내부의 이름은 이 .cpp 파일에서만 보임
// (C의 파일 범위 static과 같은 역할)
namespace
{
// constexpr (const expression)
constexpr unsigned	int	kWindowwidth	= 800;
constexpr unsigned	int	kWindowHeight	= 600;
constexpr float			kPlayerRadius	= 30.f;
constexpr float			kPlayerSpeed	= 300.f; //pixel per second (NOT pixel per frame)


// 1) 입력: 이벤트 처리
// 창을 수정해야 하므로 참조로 받는다.
void processEvents(sf::RenderWindow& window) {
	while(const std::optional event = window.pollEvent()) {
		if (event->getIf<sf::Event::Closed>()) {
			window.close();
		}
		else if(const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {
			if(keyPress->code == sf::Keyboard::Key::Escape) {
				window.close();
			}	
		}
	}
}

// 1) 입력: 실시간 키 상태 -> 이동(방향)
sf::Vector2f readMoveDirection() {
	sf::Vector2f direction{0.f, 0.f};

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) direction.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) direction.x += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) direction.y -= 1.f;  // 화면 y축은 아래가 +
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) direction.y += 1.f;
	//대각선이면 길이가 sqrt(2)이므로 정규화하여 길이 1로 통일
	//normalized()는 길이 0인 벡터에 쓰면 안됨 -> 먼저 검사
	
	if(direction != sf::Vector2f{0.f, 0.f}) direction = direction.normalized();
	if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) direction *= 2.f;

	return direction;
}



// 2) 업데이트: 게임 상태 변경
// player는 수정 대상 -> 참조(&), dt는 작은 값 -> 값으로

void update(sf::CircleShape& player, float dt) {
	const sf::Vector2f direction = readMoveDirection();
	player.move(direction * kPlayerSpeed * dt);
}

void render(sf::RenderWindow& window, const sf::CircleShape& player) {
	window.clear(sf::Color{30, 30, 40});
	window.draw(player);
	window.display();
}
} // end of namespace


int main() {
	sf::RenderWindow window(sf::VideoMode({kWindowwidth, kWindowHeight}), "Phase 1 - Moving Circle");
	window.setVerticalSyncEnabled(true);

	sf::CircleShape player(kPlayerRadius);
	player.setFillColor(sf::Color::Green);
	player.setOrigin({kPlayerRadius, kPlayerRadius});			//기준점을 원의 중심
	player.setPosition({kWindowwidth/2.f, kWindowHeight/2.f});	//화면 가운데로

	sf::Clock clock;

	while (window.isOpen())
	{
		// restart(): 지난 restart 이후 흐른 시간을 돌려주고 0부터 다시 잼
		const float dt = clock.restart().asSeconds();

		processEvents(window);	// 1) 입력
		update(player, dt);		// 2) 업데이트
		render(window, player);	// 3) 렌더
	}
}