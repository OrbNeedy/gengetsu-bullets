#pragma once
#include <SFML/Graphics.hpp>
#include "../enemies/Enemy.hpp"
#include "../Anims.hpp"
#include "../Globals.hpp"

#define MAX_ENEMY_BULLETS 1000

namespace BulletHell {
	enum SpecialProjectile {
		BOUNCE_NO_REPEAT,
		BOUNCE_LIMITED, 
		SLOW_DOWN_AND_AIM, 
		SLOW_DOWN_AND_MOVE
	};

	enum BulletState {
		BULLET_STATE_INACTIVE, 
		BULLET_STATE_SPAWNING,
		BULLET_STATE_ACTIVE,
		BULLET_STATE_DESPAWNING
	};

	struct Bullet {
		Animation *spawningAnimation;
		Animation *activeAnimation;
		Animation *despawningAnimation;
		int frame;

		// Movement related
		sf::Vector2f position;
		sf::Vector2f velocity;
		float speed;
		float deceleration;
		float acceleration;
		sf::Vector2f accelForce;
		// Used to rotate the projectile through time
		sf::Angle angularAccel;
		// Special bullets use this for their movement
		union exParams {
			int bouncesLeft;
			bool bounced[4];
			bool notStoppedYet;
		};


		float scaleX;
		float scaleY;
		float rotation;
		sf::Color color;

		// Timers 
		float animLeft;
		float timeLeft;
		float oobTime;

		BulletState state;
	};

	class BulletManager : public sf::Drawable {
	public:
		Bullet bullets[MAX_ENEMY_BULLETS]{};
		size_t next_bullet{0};
		sf::VertexArray vertices;

		BulletManager();

		void update(sf::Time elapsed);

		void setVertices(size_t index, Animation *anim);

		void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		void createBullet(EmitterParams *params);

		// Creates a bullet and sets its state to SPAWNING
		void spawnBullet(size_t index, EmitterParams* params, sf::Angle direction, float speed);

		// Sets a bullet's state to ACTIVE
		void activateBullet(size_t index);

		// Sets a bullet's state to DESPAWNING
		void despawnBullet(size_t index, bool turnToPoints);

		// Sets a bullet's state to INACTIVE
		void deactivateBullet(size_t index);
	};
}