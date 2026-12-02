#ifndef PLAT_LEVEL_H_
#define PLAT_LEVEL_H_

#include <memory>
#include <vector>

#include <raylib.h>

#include "actor.h"
#include "groundtile.h"

namespace Plat {

struct BackgroundLayer {
	Texture texture{};
	Vector2 parallaxFactor{};
	bool loopX = true;
	bool loopY = false;
};

class Level {
public:
	std::list<std::shared_ptr<Actor>> actors;
	std::list<std::shared_ptr<Solid>> solids;

	std::vector<BackgroundLayer> bgLayers;
	std::vector<Sprite> bgSprites;
	Aabb cameraBounds{};
	Vector2 cameraPosition{0, 0};
	Vector2 gravity{0, 288*5}; /* reference constant acceleration */
	Vector2 wind{0, 0}; /* reference constant velocity */

	void GenerateTestLevel(void);

	void Clear(void);
	void AddGroundTile(IVector2 pos, std::string tileSet, int tileId);
	void AddBgTile(IVector2 pos, std::string tileSet, int tileId);
	void AddBgSprite(Sprite spr);
	void AddBackgroundLayer(std::string bg, Vector2 parallaxFactor = Vector2{}, bool loopX = true, bool loopY = false);
	void Update(float dt);
	void Draw(void);
};

} // namespace Plat

#endif // PLAT_LEVEL_H_
