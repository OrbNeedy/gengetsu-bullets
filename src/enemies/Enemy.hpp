#pragma once
#include <SFML/Graphics.hpp>
#include "../Anims.hpp"

namespace BulletHell {
	enum AimMode {
		CIRCLE, 
		ANGLE, 
		RAND
	};

	struct EmitterParams {
		EmitterParams() {
			timeLeft = 15;
			count = 1;
			stack = 1;
		}

		Animation *spawning;
		Animation *active;
		Animation *despawning;

		sf::Vector2f position;
		sf::Angle angleMin;
		sf::Angle angleMax;
		// Only used when stacks is more than one
		float speedMin;
		// Only used when stacks is more than one
		float speedMax;
		// Shoots multiple projectiles at the same speed and different angles 
		int count;
		// Shoots multiple projectiles at different speeds and the same angle 
		int stack;
		// After timeLeft seconds, the projectile is despawned

		float timeLeft;
		// Sound

	};
}