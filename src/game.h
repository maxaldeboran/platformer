#ifndef PLAT_GAME_H_
#define PLAT_GAME_H_

#include <memory>
#include <vector>

#include <raylib.h>

#include "resman.h"
#include "level.h"
#include "menu.h"

namespace Plat {

class Game {
public:
	static constexpr int WIDTH = 512;
	static constexpr int HEIGHT = 288;

	enum class Scene {
		MainMenu = 0,
		Level,
		PauseMenu,
	};

	Scene scene = Scene::MainMenu;
	bool drawDebugBoxes = false;
	bool quit = false;
	IVector2 playerPosition{}; /* set from player object's methods */

	ResMan resman;
	Level level;
	Menu menu;

	int Init(void);
	int Run(void);
	int Deinit(void);
	void HandleCommand(std::string_view cmd);
private:
	RenderTexture renderTarget{};
	Rectangle renderDest{};
	Rectangle renderSource{};

	Rectangle GenerateRenderDest(void);
};

extern Game *gGame;

} // namespace Plat

#endif // PLAT_GAME_H_
