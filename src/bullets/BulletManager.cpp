#include "BulletManager.hpp"

namespace BulletHell {
	BulletManager::BulletManager() :
		vertices(sf::PrimitiveType::Triangles, MAX_ENEMY_BULLETS * 6)
	{
		// Set memory to 0, starting from the pointer and ending at pointer + size
		//memset(this, 0, sizeof(BulletManager));
		memset(bullets, 0, sizeof(bullets));
		for (Bullet bullet : bullets) {
			bullet.state = BULLET_STATE_INACTIVE;
		}
		next_bullet = 0;
	}

	// Transforms the projectile accordingly to its position, rotation and scale, taking 
	// into account the animation
	void BulletManager::setVertices(size_t index, Animation *anim) {
		Bullet *bullet = &bullets[index];
		sf::IntRect frame = anim->rect;

		sf::Vertex* triangles = &vertices[next_bullet * 6];
		sf::Vector2f position = bullet->position;
		float progress = (anim->maxTime - bullet->animLeft) / anim->maxTime;

		bullet->scaleX = anim->scaleXStart + ((anim->scaleXEnd - anim->scaleXStart) * progress);
		bullet->scaleY = anim->scaleYStart + ((anim->scaleYEnd - anim->scaleYStart) * progress);

		bullet->rotation = anim->rotationStart + ((anim->rotationEnd - anim->rotationStart) * progress);

		float offset = bullet->frame * frame.size.x;

		// Not counting position offset
		sf::Vector2f topLeft = sf::Vector2f(
			-anim->center.x * bullet->scaleX, 
			-anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 topRight = sf::Vector2f(
			frame.size.x - anim->center.x * bullet->scaleX,
			-anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 bottomLeft = sf::Vector2f(
			-anim->center.x * bullet->scaleX,
			frame.size.y - anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 bottomRight = sf::Vector2f(
			frame.size.x - anim->center.x * bullet->scaleX,
			frame.size.y - anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		triangles[0].position = position + topLeft;
		triangles[1].position = position + topRight;
		triangles[2].position = position + bottomLeft;
		triangles[3].position = position + bottomLeft;
		triangles[4].position = position + topRight;
		triangles[5].position = position + bottomRight;

		triangles[0].texCoords = sf::Vector2f(
			frame.position.x + offset, frame.position.y
		);
		triangles[1].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x + offset, frame.position.y
		);
		triangles[2].texCoords = sf::Vector2f(
			frame.position.x + offset, frame.position.y + frame.size.y
		);
		triangles[3].texCoords = sf::Vector2f(
			frame.position.x + offset, frame.position.y + frame.size.y
		);
		triangles[4].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x + offset, frame.position.y
		);
		triangles[5].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x + offset, frame.position.y + frame.size.y
		);
	}

	void BulletManager::createBullet(EmitterParams* params) {
		Bullet *bullet = &bullets[next_bullet];
		for (size_t i = 0; i < MAX_ENEMY_BULLETS; i++) {
			if (next_bullet >= MAX_ENEMY_BULLETS) {
				next_bullet = 0;
				bullet = &bullets[next_bullet];
			}

			if (bullet->state != BULLET_STATE_INACTIVE) {
				next_bullet++;
				bullet = &bullets[next_bullet];

				continue;
			}

			break;
		}

		if (next_bullet >= MAX_ENEMY_BULLETS) {
			return;
		}
		// printf("Spawning");

		spawnBullet(next_bullet, params);
		
		/*sf::Vertex* triangles = &vertices[next_bullet * 6];

		triangles[0].position = sf::Vector2f(
			position.x - (frame.size.x / 2), position.y - (frame.size.y / 2)
		);
		triangles[1].position = sf::Vector2f(
			position.x + (frame.size.x / 2), position.y - (frame.size.y / 2)
		);
		triangles[2].position = sf::Vector2f(
			position.x - (frame.size.x / 2), position.y + (frame.size.y / 2)
		);
		triangles[3].position = sf::Vector2f(
			position.x - (frame.size.x / 2), position.y + (frame.size.y / 2)
		);
		triangles[4].position = sf::Vector2f(
			position.x + (frame.size.x / 2), position.y - (frame.size.y / 2)
		);
		triangles[5].position = sf::Vector2f(
			position.x + (frame.size.x / 2), position.y + (frame.size.y / 2)
		);

		triangles[0].texCoords = sf::Vector2f(
			frame.position.x, frame.position.y
		);
		triangles[1].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x, frame.position.y
		);
		triangles[2].texCoords = sf::Vector2f(
			frame.position.x, frame.position.y + frame.size.y
		);
		triangles[3].texCoords = sf::Vector2f(
			frame.position.x, frame.position.y + frame.size.y
		);
		triangles[4].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x, frame.position.y
		);
		triangles[5].texCoords = sf::Vector2f(
			frame.position.x + frame.size.x, frame.position.y + frame.size.y
		);*/

		next_bullet++;
	}

	void BulletManager::spawnBullet(size_t index, EmitterParams *params) {
		Bullet *bullet = &bullets[index];
		bullet->state = BULLET_STATE_SPAWNING;
		bullet->position = params->position;
		bullet->timeLeft = params->timeLeft;
		bullet->animLeft = params->spawning->maxTime;

		sf::Vector2f velocity{ 0, 1 };
		velocity = velocity.rotatedBy(params->angleMin);

		bullet->velocity = velocity;
		bullet->speed = params->speedMin;

		bullet->spawningAnimation = params->spawning;
		bullet->activeAnimation = params->active;
		bullet->despawningAnimation = params->despawning;

		setVertices(next_bullet, bullet->spawningAnimation);
	}

	void BulletManager::activateBullet(size_t index) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		bullet->animLeft = bullet->activeAnimation->maxTime;
		bullet->frame = 0;

		bullet->state = BULLET_STATE_ACTIVE;

		setVertices(index, bullet->spawningAnimation);
	}

	void BulletManager::despawnBullet(size_t index, bool turnToPoints) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		bullet->animLeft = bullet->activeAnimation->maxTime;
		bullet->frame = 0;

		bullet->state = BULLET_STATE_DESPAWNING;

		setVertices(index, bullet->spawningAnimation);
	}

	void BulletManager::deactivateBullet(size_t index) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		for (size_t i = 0; i < 6; i++) {
			vertices[(index * 6) + i].position = { 0, 0 };
			vertices[(index * 6) + i].texCoords = { 0, 0 };
		}

		bullet->state = BULLET_STATE_INACTIVE;
	}

	void BulletManager::update(sf::Time elapsed) {
		float delta = elapsed.asSeconds();
		sf::Vector2f movement{ 0, 0 };

		size_t i {0};
		for (Bullet bullet : bullets) {
			// Only inactive bullets do not get updated, spawning bullets and 
			// despawning bullets need to process time
			if (bullet.state == BULLET_STATE_INACTIVE) {
				i++;
				continue;
			}

			bullet.animLeft -= delta;

			// TODO: Spawning bullets only increase animation timer and continue
			if (bullet.state == BULLET_STATE_SPAWNING) {
				// Fully activate the bullet and skip this frame 
				if (bullet.animLeft <= 0) {
					bullet.frame++;
					bullet.animLeft = bullet.activeAnimation->maxTime;
					if (bullet.frame >= bullet.activeAnimation->maxFrame) {
						activateBullet(i);
					}
				}
				setVertices(next_bullet, bullet.spawningAnimation);

				i++;
				continue;
			}

			// TODO: Despawning bullets do the same as spawning, but at the end are fully despawned
			if (bullet.state == BULLET_STATE_DESPAWNING) {
				if (bullet.animLeft <= 0) {
					bullet.frame++;
					bullet.animLeft = bullet.activeAnimation->maxTime;
					if (bullet.frame >= bullet.activeAnimation->maxFrame) {
						deactivateBullet(i);
					}
				}

				setVertices(next_bullet, bullet.despawningAnimation);

				i++;
				continue;
			}

			// By process of elimination, at this point, the projectile is in active state
			if (bullet.animLeft <= 0) {
				bullet.frame++;
				bullet.animLeft = bullet.activeAnimation->maxTime;
				if (bullet.frame >= bullet.activeAnimation->maxFrame) {
					switch (bullet.activeAnimation->loopMode)
					{
					default:
					case LOOP:
						bullet.frame = 0;
						break;
					case ONCE:
						bullet.frame--;
						break;
					}
				}
			}

			setVertices(next_bullet, bullet.activeAnimation);

			if (bullet.timeLeft <= 0) {
				// Set state to despawn
				i++;
				continue;
			}

			movement = bullet.velocity * bullet.speed * delta;
			bullet.position += movement;

			// Adding movement this way is better than setting its position, as that requires more math
			for (size_t k = 0; k < 6; k++) {
				vertices[(i * 6) + k].position += movement;
			}

			// Check out of bounds

			bullet.timeLeft -= delta;

			bullet.velocity += bullet.accelForce * delta;

			if (bullet.timeLeft <= 0) {
				despawnBullet(i, false);
			}

			i++;
		}
	}

	void BulletManager::draw(sf::RenderTarget& target, sf::RenderStates states) const {
		// apply the entity's transform -- combine it with the one that was passed by the caller
		// states.transform = sf::Transform(); 

		// apply the texture
		states.texture = &projectiles;

		// you may also override states.shader or states.blendMode if you want

		// draw the vertex array
		target.draw(vertices, states);
	}
}