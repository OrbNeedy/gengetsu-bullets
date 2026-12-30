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
		loopMode = LOOP;
		maxTime = 1;
		rect = sf::IntRect();

		scaleXStart = 1;
		scaleYStart = 1;
		scaleXEnd = 1;
		scaleYEnd = 1;

		rotationStart = 0;
		rotationEnd = 0;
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
};