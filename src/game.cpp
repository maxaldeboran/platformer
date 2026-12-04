#include "game.h"

#include <cmath>

#include "player.h"
#include "groundtile.h"

namespace Plat {

Rectangle Game::GenerateRenderDest(void)
{
	Rectangle result{};

	float w = GetScreenWidth();
	float h = GetScreenHeight();

	result.width = fminf(w, h * ((float)Game::WIDTH / Game::HEIGHT));
	result.height = fminf(h, w * ((float)Game::HEIGHT / Game::WIDTH));
	result.x = (w - result.width) * 0.5f;
	result.y = (h - result.height) * 0.5f;

	return result;
}

int Game::Init(void)
{
	SetTraceLogLevel(LOG_DEBUG);

	InitWindow(WIDTH * 2, HEIGHT * 2, "Hello World");
	if (!IsWindowReady()) {
		TraceLog(LOG_FATAL, "Failed to initialize the window");
	}

	SetExitKey(KEY_NULL);

	SetTargetFPS(60);
	SetWindowState(FLAG_WINDOW_RESIZABLE);

	renderTarget = LoadRenderTexture(WIDTH, HEIGHT);
	renderDest = GenerateRenderDest();
	renderSource.x = 0;
	renderSource.y = HEIGHT;
	renderSource.width = WIDTH;
	renderSource.height = -HEIGHT;

	menu.LoadMainMenu();

	return 0;
}

int Game::Run(void)
{
	while (!WindowShouldClose() && !quit) {
		float dt = GetFrameTime();
		Scene sceneToDo = scene;

		if (IsWindowResized()) {
			renderDest = GenerateRenderDest();
		}

		if (IsKeyPressed(KEY_F5)) {
			scene = Scene::Editor;
		}

		if (IsKeyPressed(KEY_F6)) {
			level.StoreInFile("test");
		}

		if (IsKeyPressed(KEY_F7)) {
			level.LoadFromFile("test");
		}

		if (IsKeyPressed(KEY_F9)) {
			drawDebugBoxes = !drawDebugBoxes;
		}

		switch (sceneToDo) {
			case Scene::MainMenu:
			case Scene::PauseMenu:
				menu.Update(dt);
				break;
			case Scene::Level:
				level.Update(dt);
				break;
			case Scene::Editor:
				editor.Update(dt);
				break;
		}

		BeginTextureMode(renderTarget);
		ClearBackground(BLACK);
		switch (sceneToDo) {
			case Scene::MainMenu:
				menu.Draw();
				break;
			case Scene::Level:
				level.Draw();
				break;
			case Scene::Editor:
				editor.Draw();
				break;
			case Scene::PauseMenu:
				level.Draw();
				DrawRectangle(0, 0, WIDTH, HEIGHT, Color{0, 0, 0, 128});
				menu.Draw();
		}
		EndTextureMode();

		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexturePro(renderTarget.texture, renderSource, renderDest, Vector2{}, 0.0f, WHITE);
		// DrawText(TextFormat("FPS: %i", GetFPS()), renderDest.x + 10, renderDest.y + 10, 20, BLACK);
		EndDrawing();
	}

	return 0;
}

int Game::Deinit(void)
{
	/* do nothing */
	return 0;
}

void Game::HandleCommand(std::string_view cmd) {
	if (cmd.starts_with("play")) {
		level.GenerateTestLevel();
		scene = Game::Scene::Level;
	} else if (cmd.starts_with("quit")) {
		quit = true;
	} else if (cmd.starts_with("unpause")) {
		if (scene == Game::Scene::PauseMenu) {
			scene = Game::Scene::Level;
		}
	} else if (cmd.starts_with("mainmenu")) {
		menu.LoadMainMenu();
		scene = Game::Scene::MainMenu;
	}
}

Game *gGame;

} // namespace Plat
