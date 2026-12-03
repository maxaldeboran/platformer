#include "player.h"

#include <math.h>

#include <raylib.h>

#include "game.h"

namespace Plat {

Player::Player(IVector2 pos) {
	TraceLog(LOG_DEBUG, "player constructor");
	hitbox = Aabb{.lo = {-12, -24}, .hi = {12, 0}};
	playerTexture = gGame->resman.GetTexture("Player");

	position = pos;
}

std::string Player::AsXml(void) {
	std::string text = "";
	text = text + "<player";
	text = text + " position=\"" + std::to_string(position.x) + " " + std::to_string(position.y) + "\"";
	text = text + "/>";
	return text;
}

void Player::Draw(void) {
	Rectangle dest{};
	Rectangle source{};

	int frames = 1;
	int frameOffset = 0;
	float frameTime = 1.0f;

	dest.width = 64;
	dest.height = 64;
	if (!isWalking) {
		dest.x = 5;
		dest.y = 8;
		frames = 27;
		frameOffset = 16;
		frameTime = 0.2f;
	} else {
		dest.x = 4;
		dest.y = 8;
		frames = 16;
		frameOffset = 0;
		frameTime = 0.06f;
	}

	int frame = (int)(animationTime / frameTime) % frames + frameOffset;
	source.x = 128 * (frame % 4);
	source.y = 128 * (frame / 4);
	source.width = 128;
	source.height = 128;

	if (isSpriteFlipX) {
		dest.x *= -1;
		source.width *= -1;
	}

	dest.x += position.x - 32;
	dest.y += position.y - 64;

	DrawTexturePro(playerTexture, source, dest, Vector2{}, 0.0f, WHITE);
}

void Player::Update(float dt) {
	if (IsKeyPressed(KEY_G)) {
		DeleteSelf();
	}

	constexpr float walkSpeed = 256.0f;

	int dirX = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);

	/* smooth acceleration */
	if (dirX != 0) {
		/* accelerate to walking speed in 10 frames */
		constexpr float accel = walkSpeed / (10.0f / 60);
		velocity.x += dirX * accel * dt;
	} else if (fabsf(velocity.x) > EPSILON) {
		/* deccelerate in 2 frames */
		constexpr float accel = walkSpeed / (10.0f / 60);
		int sign = Sign(velocity.x);
		velocity.x -= sign * accel * dt;
		if (sign * velocity.x <= sign * -EPSILON) {
			velocity.x = 0.0f;
		}
	}

	if (velocity.x > walkSpeed) {
		velocity.x = walkSpeed;
	} else if (velocity.x < -walkSpeed) {
		velocity.x = -walkSpeed;
	}

	int hitX = MoveX(velocity.x * dt); 
	if (hitX) {
		velocity.x = 0.0f;
	}

	float maxYVel = 288.0f;
	velocity.y += gGame->level.gravity.y * dt;
	if (velocity.y > maxYVel) {
		velocity.y = maxYVel;
	}

	if (isLanded) {
		if (velocity.y > 0.0f) {
			velocity.y = 0.0f;
		}
		if (IsKeyPressed(KEY_SPACE)) {
			velocity.y = -288.0f * 1.75f;
			isJumpControlled = true;
			isLanded = false;
		}
	}

	isJumpControlled = isJumpControlled && velocity.y < 0.0f;

	if (isJumpControlled && IsKeyReleased(KEY_SPACE)) {
		isJumpControlled = false;
		velocity.y = 0.0f;
	}

	bool hitY = MoveY(velocity.y * dt); 
	(void)hitY;

	isLanded = (velocity.y >= 0.0f && CollideAt(gGame->level.solids, position + IVector2{0, 1}));

	/* anim */

	bool wasWalking = isWalking;

	isWalking = !(isLanded && velocity.x < EPSILON &&  velocity.x > -EPSILON);

	if (isWalking != wasWalking) {
		animationTime = 0.0f;
	} else {
		animationTime += dt;
	}

	if (velocity.x >= EPSILON) {
		isSpriteFlipX = false;
	} else if (velocity.x <= -EPSILON) {
		isSpriteFlipX = true;
	}

	gGame->playerPosition = position;
}

bool Player::IsRiding(const Solid &solid)
{
	return solid.isCollidable && solid.loY() == hiY() + 1;
}

} // namespace Plat
