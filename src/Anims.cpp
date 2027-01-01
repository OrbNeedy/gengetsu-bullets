#include "Anims.hpp"

sf::Texture projectiles("assets/sprites/Projectiles.png");
sf::Texture enemies{};
sf::Texture players{};

Animation spawn_no_time{};
Animation despawn_no_time{};

Animation white_spawn{};
Animation white_active{};
Animation white_despawn{};
Animation red_spawn{};
Animation red_active{};
Animation red_despawn{};
Animation yellow_spawn{};
Animation yellow_active{};
Animation yellow_despawn{};
Animation green_spawn{};
Animation green_active{};
Animation green_despawn{};
Animation cyan_spawn{};
Animation cyan_active{};
Animation cyan_despawn{};
Animation blue_spawn{};
Animation blue_active{};
Animation blue_despawn{};
Animation pink_spawn{};
Animation pink_active{};
Animation pink_despawn{};
Animation black_spawn{};
Animation black_active{};
Animation black_despawn{};

Animation white_small{};
Animation red_small{};
Animation yellow_small{};
Animation green_small{};
Animation cyan_small{};
Animation blue_small{};
Animation pink_small{};
Animation black_small{};

Animation heart{};

void setSpawnAnimation(Animation& anim, sf::IntRect rect) {
	anim = {};
	anim.rect = rect;
	anim.center = { static_cast<float>(rect.size.x) / 2, static_cast<float>(rect.size.y) / 2 };

	anim.maxFrame = 1;
	anim.maxTime = 0.25;

	anim.scaleXStart = 1;
	anim.scaleXEnd = 0;
	anim.scaleYStart = 1;
	anim.scaleYEnd = 0;
}

void setActiveAnimation(Animation& anim, sf::IntRect rect) {
	anim = {};
	anim.rect = rect;
	anim.center = { static_cast<float>(rect.size.x) / 2, static_cast<float>(rect.size.y) / 2 };

	anim.maxFrame = 1;
	anim.maxTime = 1;
}

void setDespawnAnimation(Animation& anim, sf::IntRect rect) {
	anim = {};
	anim.rect = rect;
	anim.center = { static_cast<float>(rect.size.x) / 2, static_cast<float>(rect.size.y) / 2 };

	anim.maxFrame = 1;
	anim.maxTime = 0.15;

	anim.scaleXStart = 1;
	anim.scaleXEnd = 1.6;
	anim.scaleYStart = 1;
	anim.scaleYEnd = 1.6;

	anim.colorStart = sf::Color::White;
	anim.colorEnd = sf::Color::Transparent;
}

void loadAnimations() {
	spawn_no_time = {};
	spawn_no_time.maxTime = 0;

	despawn_no_time = {};
	despawn_no_time.maxTime = 0;

	setSpawnAnimation(white_spawn, { { 128, 0 },{ 32, 32 } });
	setActiveAnimation(white_active, { { 0, 0 },{ 16, 16 } });
	setDespawnAnimation(white_despawn, { { 0, 0 },{ 16, 16 } });

	setSpawnAnimation(red_spawn, { { 128, 32 },{ 32, 32 } });
	setActiveAnimation(red_active, { { 16, 0 },{ 16, 16 } });
	setDespawnAnimation(red_despawn, { { 16, 0 },{ 16, 16 } });

	setSpawnAnimation(yellow_spawn, { { 128, 64 },{ 32, 32 } });
	setActiveAnimation(yellow_active, { { 32, 0 },{ 16, 16 } });
	setDespawnAnimation(yellow_despawn, { { 32, 0 },{ 16, 16 } });

	setSpawnAnimation(green_spawn, { { 128, 96 },{ 32, 32 } });
	setActiveAnimation(green_active, { { 48, 0 },{ 16, 16 } });
	setDespawnAnimation(green_despawn, { { 48, 0 },{ 16, 16 } });

	setSpawnAnimation(cyan_spawn, { { 160, 0 },{ 32, 32 } });
	setActiveAnimation(cyan_active, { { 64, 0 },{ 16, 16 } });
	setDespawnAnimation(cyan_despawn, { { 64, 0 },{ 16, 16 } });

	setSpawnAnimation(blue_spawn, { { 160, 32 },{ 32, 32 } });
	setActiveAnimation(blue_active, { { 80, 0 },{ 16, 16 } });
	setDespawnAnimation(blue_despawn, { { 80, 0 },{ 16, 16 } });

	setSpawnAnimation(pink_spawn, { { 160, 64 },{ 32, 32 } });
	setActiveAnimation(pink_active, { { 96, 0 },{ 16, 16 } });
	setDespawnAnimation(pink_despawn, { { 96, 0 },{ 16, 16 } });

	setSpawnAnimation(black_spawn, { { 160, 96 },{ 32, 32 } });
	setActiveAnimation(black_active, { { 112, 0 },{ 16, 16 } });
	setDespawnAnimation(black_despawn, { { 112, 0 },{ 16, 16 } });

	setActiveAnimation(white_small, { { 0, 16 },{ 16, 16 } });
	setActiveAnimation(red_small, { { 16, 16 },{ 16, 16 } });
	setActiveAnimation(yellow_small, { { 32, 16 },{ 16, 16 } });
	setActiveAnimation(green_small, { { 48, 16 },{ 16, 16 } });
	setActiveAnimation(cyan_small, { { 64, 16 },{ 16, 16 } });
	setActiveAnimation(blue_small, { { 80, 16 },{ 16, 16 } });
	setActiveAnimation(pink_small, { { 96, 16 },{ 16, 16 } });
	setActiveAnimation(black_small, { { 112, 16 },{ 16, 16 } });

	heart.rect = { { 0, 32 },{ 16, 16 } };
	heart.center = { 8, 8 };

	heart.maxFrame = 4;
	heart.maxTime = 0.2;
}