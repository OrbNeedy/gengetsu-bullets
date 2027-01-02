#pragma once

enum BulletState {
	BULLET_STATE_INACTIVE,
	BULLET_STATE_SPAWNING,
	BULLET_STATE_ACTIVE,
	BULLET_STATE_DESPAWNING
};

enum SpecialProjectile {
	NONE,
	BOUNCE_NO_REPEAT,
	BOUNCE_LIMITED,
	SLOW_DOWN_AND_AIM,
	SLOW_DOWN_AND_MOVE
};

union exParams {
	exParams() {};

	int bouncesLeft;
	bool bounced[4];
	struct {
		bool notStoppedYet;
		sf::Vector2f newDirection;
		float newSpeed;
	};
};