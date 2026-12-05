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
	std::string name;

	std::string AsXml(void);
};

class Level {
public:
	std::list<std::shared_ptr<Actor>> actors;
	std::list<std::shared_ptr<Solid>> solids;

	std::vector<BackgroundLayer> bgLayers;
	Aabb cameraBounds{};
	Vector2 cameraPosition{0, 0};
	Vector2 gravity{0, 288*5}; /* reference constant acceleration */
	Vector2 wind{0, 0}; /* reference constant velocity */

	std::string loadedLevel = "";
	bool isLoadedSuccessfully = false;

	void GenerateTestLevel(void);
	bool StoreInFile(std::string levelName);
	bool LoadFromFile(std::string levelName);

	void Clear(void);
	void AddGroundTile(IVector2 pos, std::string tileSet, int tileId);
	void AddBackgroundLayer(std::string bg, Vector2 parallaxFactor = Vector2{}, bool loopX = true, bool loopY = false);
	std::shared_ptr<Actor> GetActorAtPoint(IVector2 point);
	std::shared_ptr<Solid> GetSolidAtPoint(IVector2 point);

	void Update(float dt);
	void DeletionPass(void);
	void Draw(void);
	void DrawBackgrounds(Vector2 camPos);
	void DrawObjects(Vector2 camPos);
	void DrawDebugBoxes(Vector2 camPos);
};

} // namespace Plat

#endif // PLAT_LEVEL_H_
