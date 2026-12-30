#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Globals.hpp"
#include "bullets/BulletManager.hpp"
#include "Anims.hpp"

int main()
{
	sf::RenderWindow window( sf::VideoMode( { WINDOW_WIDTH, WINDOW_HEIGHT } ), "Gengetsu" );
	window.setFramerateLimit(60);

	BulletHell::BulletManager manager{};
	//sf::Sprite sprite{projectiles};
	//sprite.setTextureRect({ { 0, 0 },{ 8, 8 } });
	Animation spawn{};
	spawn.rect = { { 128, 32 }, { 32, 32 } };
	spawn.center = { 16, 16 };
	spawn.maxFrame = 1;
	spawn.maxTime = 0.2;
	spawn.scaleXStart = 1;
	spawn.scaleXEnd = 0;
	spawn.scaleYStart = 1;
	spawn.scaleYEnd = 0;

	Animation active{};
	active.rect = { { 16, 0 },{ 16, 16 } };
	active.center = { 8, 8 };
	active.maxFrame = 1;
	active.scaleXStart = 1;
	active.scaleXEnd = 1;
	active.scaleYStart = 1;
	active.scaleYEnd = 1;

	Animation despawn{};
	despawn.rect = { { 16, 0 },{ 16, 16 } };
	despawn.center = { 8, 8 };
	despawn.maxFrame = 1;
	despawn.scaleXStart = 1;
	despawn.scaleXEnd = 2;
	despawn.scaleYStart = 1;
	despawn.scaleYEnd = 2;

	sf::Clock clock;
	float bulletTimer = 0;
	BulletHell::EmitterParams params{ };
	params.angleMin = sf::degrees(0);
	params.speedMin = 80;
	params.position = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	params.spawning = &spawn;
	params.active = &active;
	params.despawning = &despawn;
	//params.spriteRect = { { 0, 0 }, { 16, 16 } };
	//params.spriteCenter = { 8, 8 };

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

		if (bulletTimer >= 0.5) {
			manager.createBullet(&params);
			bulletTimer = 0;
		}
		else {
			bulletTimer += elapsed.asSeconds();
		}

		manager.update(elapsed);

		window.clear();
		window.draw(manager);
		//window.draw(sprite);
		window.display();
	}
}
