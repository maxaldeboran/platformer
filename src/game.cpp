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

	result.width = fminf(w, h * Game::WIDTH / Game::HEIGHT);
	result.height = fminf(h, w * Game::HEIGHT / Game::WIDTH);
	result.x = (w - result.width) * 0.5f;
	result.y = (h - result.height) * 0.5f;

	return result;
}

static void MakeLevel1(Level &level)
{
	level = Level();

	int tileWidth = 80;
	int tileHeight = 9;

	level.cameraBounds = { {0, Game::HEIGHT - tileHeight * 32}, {tileWidth * 32, Game::HEIGHT} };
	level.actors.push_back(std::make_shared<Player>(IVector2{100, 100}));

	level.AddBackgroundLayer("level1-0");
	level.AddBackgroundLayer("level1-1", Vector2{1.0f / 9.0f, 1.0f / 9.0f});
	level.AddBackgroundLayer("level1-2", Vector2{1.0f / 6.0f, 1.0f / 6.0f});
	level.AddBackgroundLayer("level1-3", Vector2{1.0f / 3.0f, 1.0f / 3.0f});

	/* ground */
	for (int i = 0; i < tileWidth; i++) {
		level.AddGroundTile({32 * i, 224}, "level1", 1);
		level.AddGroundTile({32 * i, 256}, "level1", 2);
	}

	/* off camera vertical borders */
	for (int i = 0; i < tileHeight + 10; i++) {
		level.AddGroundTile({-32,            256 - i * 32}, "level1", 0);
		level.AddGroundTile({tileWidth * 32, 256 - i * 32}, "level1", 0);
	}
}

int Game::Init(void)
{
	SetTraceLogLevel(LOG_DEBUG);

	InitWindow(WIDTH * 2, HEIGHT * 2, "Hello World");
	if (!IsWindowReady()) {
		TraceLog(LOG_FATAL, "Failed to initialize the window");
	}

	SetTargetFPS(60);
	SetWindowState(FLAG_WINDOW_RESIZABLE);

	renderTarget = LoadRenderTexture(WIDTH, HEIGHT);
	renderDest = GenerateRenderDest();
	renderSource.x = 0;
	renderSource.y = HEIGHT;
	renderSource.width = WIDTH;
	renderSource.height = -HEIGHT;

	MakeLevel1(level);

	return 0;
}

int Game::Run(void)
{
	while (!WindowShouldClose()) {
		if (IsWindowResized()) {
			renderDest = GenerateRenderDest();
		}

		if (IsKeyPressed(KEY_F1)) {
			drawDebugBoxes = !drawDebugBoxes;
		}

		level.Update(GetFrameTime());

		BeginTextureMode(renderTarget);
		ClearBackground(BLACK);

		gGame->level.Draw();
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

Game *gGame;

} // namespace Plat
