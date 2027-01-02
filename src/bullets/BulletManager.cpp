#include "BulletManager.hpp"

namespace BulletHell {
	BulletManager::BulletManager() :
		vertices(sf::PrimitiveType::Triangles, MAX_ENEMY_BULLETS * 6)
	{
		for (Bullet &bullet : bullets) {
			bullet.state = BULLET_STATE_INACTIVE;
		}
		next_bullet = 0;
	}

	// Transforms the projectile accordingly to its position, rotation and scale, taking 
	// into account the animation
	void BulletManager::setVertices(size_t index, Animation *anim) {
		// ZXShady helped me make this work properly 
		// Also helped me improve the code quality
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet *bullet = &bullets[index];

		sf::IntRect frame = anim->rect;

		sf::Vertex* triangles = &vertices[index * 6];
		sf::Vector2f position = bullet->position;
		float progress = (anim->maxTime - bullet->animLeft) / anim->maxTime;

		bullet->scaleX = anim->scaleXStart + ((anim->scaleXEnd - anim->scaleXStart) * progress);
		bullet->scaleY = anim->scaleYStart + ((anim->scaleYEnd - anim->scaleYStart) * progress);

		bullet->rotation = anim->rotationStart + ((anim->rotationEnd - anim->rotationStart) * progress);

		bullet->color.r = anim->colorStart.r + ((anim->colorEnd.r - anim->colorStart.r) * progress);
		bullet->color.g = anim->colorStart.g + ((anim->colorEnd.g - anim->colorStart.g) * progress);
		bullet->color.b = anim->colorStart.b + ((anim->colorEnd.b - anim->colorStart.b) * progress);
		bullet->color.a = anim->colorStart.a + ((anim->colorEnd.a - anim->colorStart.a) * progress);

		float offset = bullet->frame * frame.size.x;

		// Not counting position offset
		sf::Vector2f topLeft = sf::Vector2f(
			-anim->center.x * bullet->scaleX, 
			-anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 topRight = sf::Vector2f(
			(frame.size.x - anim->center.x) * bullet->scaleX,
			-anim->center.y * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 bottomLeft = sf::Vector2f(
			-anim->center.x * bullet->scaleX,
			(frame.size.y - anim->center.y) * bullet->scaleY
		).rotatedBy(sf::radians(bullet->rotation));

		sf::Vector2 bottomRight = sf::Vector2f(
			(frame.size.x - anim->center.x) * bullet->scaleX,
			(frame.size.y - anim->center.y) * bullet->scaleY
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

		triangles[0].color = bullet->color;
		triangles[1].color = bullet->color;
		triangles[2].color = bullet->color;
		triangles[3].color = bullet->color;
		triangles[4].color = bullet->color;
		triangles[5].color = bullet->color;
	}

	void BulletManager::createBullet(EmitterParams* params) {
		sf::Angle baseDir{params->angleBase};
		sf::Angle angleChange = sf::Angle::Zero;

		if (params->count > 1) {
			angleChange = 2 * params->angleMax / (params->count - 1);
		}

		float speed = params->speedMin;
		float speedChange = params->speedMax - params->speedMin;
		sf::Angle dir = baseDir;

		switch (params->aimMode)
		{
		default:
		case ANGLE:
			baseDir -= params->angleMax;
			break;
		case CIRCLE:
			angleChange = sf::degrees(360) / params->count;
			break;
		case RAND:
			break;
		}

		for (size_t i = 0; i < params->stack; i++) {
			speed = params->speedMin + (speedChange * i);
			for (size_t k = 0; k < params->count; k++) {
				dir = baseDir + (angleChange * k);
				spawnBullet(next_bullet, params, dir, speed);
			}
		}

		next_bullet++;
	}

	void BulletManager::spawnBullet(size_t index, EmitterParams *params, 
		sf::Angle direction, float speed) {
		Bullet* bullet = &bullets[next_bullet];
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

		bullet->state = BULLET_STATE_SPAWNING;

		bullet->special = params->special;
		bullet->specialParams = params->specialParams;

		bullet->position = params->position;
		bullet->timeLeft = params->timeLeft;
		bullet->animLeft = params->spawning->maxTime;

		sf::Vector2f velocity{ 0, 1 };
		velocity = velocity.rotatedBy(direction);

		bullet->velocity = velocity;
		bullet->speed = speed;

		bullet->deceleration = params->deceleration;
		bullet->acceleration = params->acceleration;
		bullet->accelForce = params->accelForce;
		bullet->angularAccel = params->angularAccel;

		bullet->spawningAnimation = params->spawning;
		bullet->activeAnimation = params->active;
		bullet->despawningAnimation = params->despawning;

		setVertices(index, bullet->spawningAnimation);
	}

	void BulletManager::activateBullet(size_t index) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		bullet->animLeft = bullet->activeAnimation->maxTime;
		bullet->frame = 0;

		bullet->state = BULLET_STATE_ACTIVE;

		setVertices(index, bullet->activeAnimation);
	}

	void BulletManager::despawnBullet(size_t index, bool turnToPoints) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		bullet->animLeft = bullet->despawningAnimation->maxTime;
		bullet->frame = 0;

		bullet->state = BULLET_STATE_DESPAWNING;

		setVertices(index, bullet->despawningAnimation);
	}

	void BulletManager::deactivateBullet(size_t index) {
		if (index >= MAX_ENEMY_BULLETS) {
			return;
		}

		Bullet* bullet = &bullets[index];

		bullet->frame = 0;

		sf::Vertex* triangles = &vertices[index * 6];
		for (size_t i = 0; i < 6; i++) {
			triangles[i].position = { 0, 0 };
			triangles[i].texCoords = { 0, 0 };
		}

		bullet->state = BULLET_STATE_INACTIVE;
	}

	void BulletManager::update(sf::Time elapsed) {
		float delta = elapsed.asSeconds();
		sf::Vector2f movement{ 0, 0 };

		size_t i {0};
		for (Bullet &bullet : bullets) {
			// Only inactive bullets do not get updated, spawning bullets and 
			// despawning bullets need to process time
			if (bullet.state == BULLET_STATE_INACTIVE) {
				i++;
				continue;
			}

			bullet.animLeft -= delta;

			if (bullet.state == BULLET_STATE_SPAWNING) {
				// Fully activate the bullet and skip this frame 
				setVertices(i, bullet.spawningAnimation);
				if (bullet.animLeft <= 0) {
					bullet.frame++;
					bullet.animLeft = bullet.spawningAnimation->maxTime;
					if (bullet.frame >= bullet.spawningAnimation->maxFrame) {
						activateBullet(i);
					}
				}

				i++;
				continue;
			}

			if (bullet.state == BULLET_STATE_DESPAWNING) {
				setVertices(i, bullet.despawningAnimation);
				if (bullet.animLeft <= 0) {
					bullet.frame++;
					bullet.animLeft = bullet.despawningAnimation->maxTime;
					if (bullet.frame >= bullet.despawningAnimation->maxFrame) {
						deactivateBullet(i);
					}
				}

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

			if (bullet.timeLeft <= 0) {
				deactivateBullet(i);
				i++;
				continue;
			}

			movement = bullet.velocity * bullet.speed * delta;
			movement += bullet.accelForce * delta;

			bullet.position += movement;

			updateSpecial(elapsed, i);

			setVertices(i, bullet.activeAnimation);

			if (bullet.position.x < 0 || bullet.position.x > WINDOW_WIDTH || 
				bullet.position.y < 0 || bullet.position.y > WINDOW_HEIGHT) {
				bullet.oobTime += delta;
				if (bullet.oobTime >= 3) {
					deactivateBullet(i);
				}
			}
			else {
				bullet.oobTime = 0;
			}

			bullet.timeLeft -= delta;

			bullet.speed += bullet.acceleration * delta;
			bullet.speed -= (bullet.deceleration * bullet.speed * delta);
			bullet.velocity = bullet.velocity.rotatedBy(bullet.angularAccel * delta);

			if (bullet.timeLeft <= 0) {
				despawnBullet(i, false);
			}

			i++;
		}
	}

	void BulletManager::updateSpecial(sf::Time elapsed, size_t index) {
		Bullet &bullet = bullets[index];

		switch (bullet.special)
		{
		default:
			break;
		case BOUNCE_NO_REPEAT:
			if (bullet.specialParams.bounced[0] && bullet.position.y <= GAME_REGION_TOP) {
				bullet.specialParams.bounced[0] = false;
				bullet.position.y = GAME_REGION_TOP + 1;
				bullet.velocity.y *= -1;
			}
			if (bullet.specialParams.bounced[1] && bullet.position.x >= GAME_REGION_RIGHT) {
				bullet.specialParams.bounced[1] = false;
				bullet.position.x = GAME_REGION_RIGHT - 1;
				bullet.velocity.x *= -1;
			}
			if (bullet.specialParams.bounced[2] && bullet.position.y >= GAME_REGION_BOTTOM) {
				bullet.specialParams.bounced[2] = false;
				bullet.position.y = GAME_REGION_BOTTOM - 1;
				bullet.velocity.y *= -1;
			}
			if (bullet.specialParams.bounced[3] && bullet.position.x <= GAME_REGION_LEFT) {
				bullet.specialParams.bounced[3] = false;
				bullet.position.x = GAME_REGION_LEFT + 1;
				bullet.velocity.x *= -1;
			}
			break;
		case BOUNCE_LIMITED:
			if (bullet.specialParams.bouncesLeft <= 0) {
				break;
			}

			if (bullet.position.y <= GAME_REGION_TOP) {
				bullet.position.y = GAME_REGION_TOP + 1;
				bullet.velocity.y *= -1;
				bullet.specialParams.bouncesLeft--;
			}
			if (bullet.position.x >= GAME_REGION_RIGHT) {
				bullet.position.x = GAME_REGION_RIGHT - 1;
				bullet.velocity.x *= -1;
				bullet.specialParams.bouncesLeft--;
			}
			if (bullet.position.y >= GAME_REGION_BOTTOM) {
				bullet.position.y = GAME_REGION_BOTTOM - 1;
				bullet.velocity.y *= -1;
				bullet.specialParams.bouncesLeft--;
			}
			if (bullet.position.x <= GAME_REGION_LEFT) {
				bullet.position.x = GAME_REGION_LEFT + 1;
				bullet.velocity.x *= -1;
				bullet.specialParams.bouncesLeft--;
			}
			break;
		case SLOW_DOWN_AND_MOVE:
			if (bullet.specialParams.notStoppedYet) {
				bullet.speed *= 0.95f;
				bullet.oobTime = 0;
				if (bullet.speed <= 1) {
					bullet.specialParams.notStoppedYet = false;
					bullet.speed = bullet.specialParams.newSpeed;
					bullet.velocity = bullet.specialParams.newDirection;
				}
			}
			break;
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