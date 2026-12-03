#include "solid.h"

#include <cmath>

#include "game.h"

namespace Plat {

/* default virtual method impl */
void Solid::Update(float dt)
{
	(void)dt;
}

/* default virtual method impl */
void Solid::Draw(void)
{
	/* do nothing */
}

static bool OverlapCheck(Solid *solid, std::shared_ptr<Actor> &actor)
{
	return AabbsOverlap(solid->GetHitboxTranslated(), actor->GetHitboxTranslated());
}

/* default virtual method impl */
std::string Solid::AsXml(void)
{
	/* not all solids should serialized so we don't do that by default */
	return "";
}

void Solid::Move(float amountX, float amountY)
{
	xRemainder += amountX;
	yRemainder += amountY;
	int moveX = roundf(xRemainder);
	int moveY = roundf(yRemainder);

	if (moveX == 0 && moveY == 0) {
		return;
	}

	for (auto &actor : gGame->level.actors) {
		actor->isRidingCurrent = actor->IsRiding(*this);
	}

	isCollidable = false;

	xRemainder -= moveX;
	position.x += moveX;

	if (moveX > 0) {
		for (auto &actor : gGame->level.actors) {
			if (OverlapCheck(this, actor)) {
				bool hit = actor->MoveX(hiX() - actor->loX() + 1);
				if (hit) actor->Squish();
			} else if (actor->isRidingCurrent) {
				actor->MoveX(moveX);
			}
		}
	} else if (moveX < 0) {
		for (auto &actor : gGame->level.actors) {
			if (OverlapCheck(this, actor)) {
				bool hit = actor->MoveX(loX() - actor->hiX() - 1);
				if (hit) actor->Squish();
			} else if (actor->isRidingCurrent) {
				actor->MoveX(moveX);
			}
		}
	}

	yRemainder -= moveY;
	position.y += moveY;

	if (moveY > 0) {
		for (auto &actor : gGame->level.actors) {
			if (OverlapCheck(this, actor)) {
				bool hit = actor->MoveY(hiY() - actor->loY() + 1);
				if (hit) actor->Squish();
			} else if (actor->isRidingCurrent) {
				actor->MoveY(moveY);
			}
		}
	} else if (moveY < 0) {
		for (auto &actor : gGame->level.actors) {
			if (OverlapCheck(this, actor)) {
				bool hit = actor->MoveY(loY() - actor->hiY() - 1);
				if (hit) actor->Squish();
			} else if (actor->isRidingCurrent) {
				actor->MoveY(moveY);
			}
		}
	}

	isCollidable = true;
}

} // namespace Plat
