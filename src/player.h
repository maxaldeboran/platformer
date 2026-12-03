#ifndef PLAT_PLAYER_H_
#define PLAT_PLAYER_H_

#include "actor.h"

namespace Plat {

class Player : public virtual Actor {
public:
	Vector2 velocity{};
	bool isLanded = false;
	bool isJumpControlled = false;

	Player(IVector2 position);
	void Update(float dt) override;
	void Draw(void) override;
	bool IsRiding(const Solid &solid) override;
	std::string AsXml(void) override;
private:
	Texture playerTexture{};
	float animationTime = 0.0f;
	bool isSpriteFlipX = false;
	bool isWalking = false;
};

} // namespace Plat

#endif // PLAT_PLAYER_H_
