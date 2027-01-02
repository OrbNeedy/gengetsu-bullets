#pragma once
#include <SFML/Graphics.hpp>
#include "../Anims.hpp"
#include "../bullets/BulletData.hpp"

namespace BulletHell {
	enum AimMode {
		CIRCLE, 
		ANGLE, 
		RAND, 
		ANGLE_AIMED,
		CIRCLE_AIMED
	};

	struct EmitterParams {
		EmitterParams() {
			timeLeft = 10;
			count = 1;
			stack = 1;
			angleBase = sf::Angle::Zero;
			angularAccel = sf::Angle::Zero;
			deceleration = 0;
			acceleration = 0;
			accelForce = sf::Vector2f{};
			aimMode = ANGLE;
			special = NONE;
		}

		SpecialProjectile special;
		exParams specialParams;

		Animation *spawning;
		Animation *active;
		Animation *despawning;

		sf::Vector2f position;

		sf::Angle angularAccel;
		float deceleration;
		float acceleration;
		sf::Vector2f accelForce;
		
		AimMode aimMode;
		
		// Angle 0 aims directly down (0, 1)
		sf::Angle angleBase;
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