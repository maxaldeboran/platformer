#ifndef PLAT_LEVEL_H_
#define PLAT_LEVEL_H_

#include <memory>
#include <vector>

#include <raylib.h>

#include "actor.h"

namespace Plat {

struct BackgroundLayer {
	Texture texture{};
};

class Level {
public:
	std::list<std::shared_ptr<Actor>> actors;
	std::list<std::shared_ptr<Solid>> solids;

	std::vector<BackgroundLayer> bgLayers;
	Vector2 cameraPosition{0, 0};
	Vector2 gravity{0, 288*5}; /* reference constant acceleration */
	Vector2 wind{0, 0}; /* reference constant velocity */

	void AddGroundTile(IVector2 pos, std::string tileSet = "default", int tileId = 0);
	void Update(float dt);
	void Draw(void);
};

} // namespace Plat

#endif // PLAT_LEVEL_H_
