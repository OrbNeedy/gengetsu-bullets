#pragma once
#include <SFML/Graphics.hpp>

extern sf::Texture projectiles;
extern sf::Texture enemies;
extern sf::Texture players;

enum AnimationDirection {
	ONCE = 0, 
	LOOP = 1, 
	PING_PONG = 2
};

struct Animation {
	Animation() {
		loopMode = LOOP;
		maxTime = 1;
		rect = sf::IntRect();

		scaleXStart = 1;
		scaleYStart = 1;
		scaleXEnd = 1;
		scaleYEnd = 1;

		rotationStart = 0;
		rotationEnd = 0;

		colorStart = sf::Color::White;
		colorEnd = sf::Color::White;
	}

	sf::IntRect rect;
	sf::Vector2f center;
	int maxFrame;
	AnimationDirection loopMode;

	float maxTime;

	float rotationStart;
	float rotationEnd;

	float scaleXStart;
	float scaleXEnd;
	float scaleYStart;
	float scaleYEnd;

	sf::Color colorStart;
	sf::Color colorEnd;
};

extern Animation spawn_no_time;
extern Animation despawn_no_time;

extern Animation white_spawn;
extern Animation white_active;
extern Animation white_despawn;
extern Animation red_spawn;
extern Animation red_active;
extern Animation red_despawn;
extern Animation yellow_spawn;
extern Animation yellow_active;
extern Animation yellow_despawn;
extern Animation green_spawn;
extern Animation green_active;
extern Animation green_despawn;
extern Animation cyan_spawn;
extern Animation cyan_active;
extern Animation cyan_despawn;
extern Animation blue_spawn;
extern Animation blue_active;
extern Animation blue_despawn;
extern Animation pink_spawn;
extern Animation pink_active;
extern Animation pink_despawn;
extern Animation black_spawn;
extern Animation black_active;
extern Animation black_despawn;

extern Animation white_small;
extern Animation red_small;
extern Animation yellow_small;
extern Animation green_small;
extern Animation cyan_small;
extern Animation blue_small;
extern Animation pink_small;
extern Animation black_small;

extern Animation heart;

void setSpawnAnimation(Animation& anim, sf::IntRect rect);

void setActiveAnimation(Animation& anim, sf::IntRect rect);

void setDespawnAnimation(Animation& anim, sf::IntRect rect);

void loadAnimations();