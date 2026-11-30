#ifndef PLAT_GAME_H_
#define PLAT_GAME_H_

#include <memory>
#include <vector>

#include <raylib.h>

#include "resman.h"
#include "solid.h"
#include "level.h"

namespace Plat {

class Game {
public:
	static constexpr int WIDTH = 512;
	static constexpr int HEIGHT = 288;
	bool drawDebugBoxes = false;
	IVector2 playerPosition{};

	ResMan resman;
	Level level;

	int Init(void);
	int Run(void);
	int Deinit(void);
private:
	RenderTexture renderTarget{};
	Rectangle renderDest{};
	Rectangle renderSource{};

	Rectangle GenerateRenderDest(void);
};

extern Game *gGame;

} // namespace Plat

#endif // PLAT_GAME_H_
