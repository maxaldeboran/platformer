#include "actor.h"

#include <cmath>

#include "game.h"

namespace Plat {

/* default virtual method impl */
void Actor::Update(float dt)
{
	(void)dt;
}

/* default virtual method impl */
void Actor::Draw(void)
{
	/* do nothing */
}

/* default virtual method impl */
bool Actor::IsRiding(const Solid &solid)
{
	(void)solid;
	return false;
}

/* default virtual method impl */
void Actor::Squish(void)
{
	DeleteSelf();
}

/* default virtual method impl */
std::string Actor::AsXml(void)
{
	/* not all actors should serialized so we don't do that by default */
	return "";
}

bool Actor::CollideAt(const std::list<std::shared_ptr<Solid>> &solids, IVector2 position)
{
	Aabb box = hitbox.Translated(position);

	for (auto &solid : solids) {
		Aabb other = solid->GetHitboxTranslated();

		if (solid->isCollidable && AabbsOverlap(box, other)) {
			return true;
		}
	}

	return false;
}

bool Actor::MoveX(float amount)
{
	xRemainder += amount;
	int move = roundf(xRemainder);

	int sign = Sign(move);
	xRemainder -= move;
	while (move != 0) {
		if (!CollideAt(gGame->level.solids, position + IVector2{sign, 0})) {
			move -= sign;
			position.x += sign;
		} else {
			return true;
		}
	}

	return false;
}

bool Actor::MoveY(float amount)
{
	yRemainder += amount;
	int move = roundf(yRemainder);

	int sign = Sign(move);
	yRemainder -= move;
	while (move != 0) {
		if (!CollideAt(gGame->level.solids, position + IVector2{0, sign})) {
			move -= sign;
			position.y += sign;
		} else {
			return true;
		}
	}

	return false;
}

} // namespace Plat
