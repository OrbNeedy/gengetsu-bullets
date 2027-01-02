#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Anims.hpp"
#include "Globals.hpp"
#include "bullets/BulletManager.hpp"

int main()
{
	sf::RenderWindow window( sf::VideoMode( { WINDOW_WIDTH, WINDOW_HEIGHT } ), "Gengetsu" );
	window.setFramerateLimit(60);

	BulletHell::BulletManager manager{};

	loadAnimations();
	projectiles.setSmooth(false);

	sf::Clock clock;
	float bulletTimer = 0;
	BulletHell::EmitterParams params{ };
	params.aimMode = BulletHell::CIRCLE;
	params.angleMax = sf::degrees(90);
	params.count = 12;
	params.timeLeft = 30;
	params.speedMin = 180;
	params.speedMax = 120;
	params.special = SLOW_DOWN_AND_MOVE;
	params.specialParams.notStoppedYet = true;
	params.specialParams.newDirection = sf::Vector2f{1, 0};
	params.specialParams.newSpeed = 100;
	params.acceleration = 0;
	params.deceleration = 0;
	params.angularAccel = sf::degrees(60);
	params.accelForce = sf::Vector2f(0, 0);
	params.position = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	params.spawning = &pink_spawn;
	params.active = &heart;
	params.despawning = &despawn_no_time;

	BulletHell::EmitterParams smallParams{};
	smallParams.aimMode = BulletHell::CIRCLE;
	smallParams.angleBase = sf::degrees(180);
	smallParams.angleMax = sf::degrees(90);
	smallParams.count = 10;
	smallParams.stack = 4;
	smallParams.speedMin = 60;
	smallParams.speedMax = 120;
	smallParams.angularAccel = sf::degrees(25);
	smallParams.deceleration = -1;
	smallParams.position = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	smallParams.spawning = &white_spawn;
	smallParams.active = &white_small;
	smallParams.despawning = &white_despawn;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		sf::Time elapsed = clock.getElapsedTime();

		if (!window.hasFocus()) {
			if (clock.isRunning()) {
				clock.stop();
			}
			continue;
		}
		else {
			if (!clock.isRunning()) {
				clock.start();
			}
		}
		clock.restart();

		if (bulletTimer >= 1.6) {
			manager.createBullet(&params);
			// manager.createBullet(&smallParams);
			bulletTimer = 0;
		}
		else {
			bulletTimer += elapsed.asSeconds();
		}

		manager.update(elapsed);

		window.clear();
		window.draw(manager);
		window.display();
	}
}
