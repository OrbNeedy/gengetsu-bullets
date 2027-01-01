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
	params.angleMin = sf::degrees(0);
	params.speedMin = 80;
	params.position = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	params.spawning = &pink_spawn;
	params.active = &heart;
	params.despawning = &despawn_no_time;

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

		if (bulletTimer >= 0.8) {
			manager.createBullet(&params);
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
