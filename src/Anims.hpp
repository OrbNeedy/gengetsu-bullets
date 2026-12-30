#pragma once
#include <SFML/Graphics.hpp>

static sf::Texture projectiles("assets/sprites/Projectiles.png");
const sf::Texture sprites;

enum AnimationDirection {
	ONCE = 0, 
	LOOP = 1, 
	PING_PONG = 2
};

struct Animation {
	Animation() {
		sheet = &projectiles;
		loopMode = LOOP;
		maxTime = 1;
		rect = sf::IntRect();
		rotationStart = 0;
		rotationEnd = 0;
	}

	sf::Texture *sheet;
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
};