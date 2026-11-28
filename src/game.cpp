#include "game.h"

#include <cmath>

#include "player.h"
#include "groundtile.h"

namespace Plat {

static const IVector2 gBlockPositions[] = {
	{ 0, 0 },
	{ 0, 32 },
	{ 0, 64 },
	{ 0, 96 },
	{ 0, 128 },
	{ 0, 160 },
	{ 0, 192 },
	{ 0, 224 },
	{ 0, 256 },

	{ 480, 0 },
	{ 480, 32 },
	{ 480, 64 },
	{ 480, 96 },
	{ 480, 128 },
	{ 480, 160 },
	{ 480, 192 },
	{ 480, 224 },
	{ 480, 256 },

	{ 32,  0 },
	{ 64,  0 },
	{ 96,  0 },
	{ 128, 0 },
	{ 160, 0 },
	{ 192, 0 },
	{ 224, 0 },
	{ 256, 0 },
	{ 288, 0 },
	{ 320, 0 },
	{ 352, 0 },
	{ 384, 0 },
	{ 416, 0 },
	{ 448, 0 },

	{ 32,  256 },
	{ 64,  256 },
	{ 96,  256 },
	{ 128, 256 },
	{ 160, 256 },
	{ 192, 256 },
	{ 224, 256 },
	{ 256, 256 },
	{ 288, 256 },
	{ 320, 256 },
	{ 352, 256 },
	{ 384, 256 },
	{ 416, 256 },
	{ 448, 256 },
};

static Rectangle GenerateDest(void)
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

int Game::Run(void)
{
	SetTraceLogLevel(LOG_DEBUG);

	InitWindow(WIDTH * 2, HEIGHT * 2, "Hello World");
	if (!IsWindowReady()) {
		TraceLog(LOG_FATAL, "Failed to initialize the window");
	}

	SetTargetFPS(60);
	SetWindowState(FLAG_WINDOW_RESIZABLE);

	Player player{};
	player.position = {100, 100};
	gGame->level.actors.push_back(std::make_shared<Player>(Player(player)));

	for (size_t i = 0; i < sizeof(gBlockPositions) / sizeof(*gBlockPositions); i++) {
		IVector2 pos = gBlockPositions[i];
		gGame->level.solids.push_back(std::make_shared<GroundTile>(pos));
	}

	Texture bg0 = gGame->resman.GetTexture("backgrounds/level1-0");
	Texture bg1 = gGame->resman.GetTexture("backgrounds/level1-1");
	Texture bg2 = gGame->resman.GetTexture("backgrounds/level1-2");
	Texture bg3 = gGame->resman.GetTexture("backgrounds/level1-3");

	bool drawDebugBoxes = false;

	RenderTexture target = LoadRenderTexture(WIDTH, HEIGHT);
	Rectangle dest = GenerateDest();
	Rectangle source{};

	source.x = 0;
	source.y = HEIGHT;
	source.width = WIDTH;
	source.height = -HEIGHT;

	while (!WindowShouldClose()) {
		if (IsWindowResized()) {
			dest = GenerateDest();
		}

		gGame->level.Update(GetFrameTime());

		if (IsKeyPressed(KEY_F1)) {
			drawDebugBoxes = !drawDebugBoxes;
		}

		BeginTextureMode(target);
		ClearBackground(BLACK);

		DrawTexture(bg0, 0, 0, WHITE);
		DrawTexture(bg1, 0, 0, WHITE);
		DrawTexture(bg2, 0, 0, WHITE);
		DrawTexture(bg3, 0, 0, WHITE);

		for (auto &actor : gGame->level.actors) {
			actor->Draw();
		}

		for (auto &solid : gGame->level.solids) {
			solid->Draw();
		}

		if (drawDebugBoxes) {
			for (auto &actor : gGame->level.actors) {
				Rectangle rec = actor->GetHitboxTranslated().AsRec();
				DrawRectangleLinesEx(rec, 1.0f, RED);
			}

			for (auto &solid : gGame->level.solids) {
				Rectangle rec = solid->GetHitboxTranslated().AsRec();
				DrawRectangleLinesEx(rec, 1.0f, BLUE);
			}
		}
		EndTextureMode();

		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexturePro(target.texture, source, dest, Vector2{}, 0.0f, WHITE);
		DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 20, BLACK);
		EndDrawing();
	}

	return 0;
}

Game *gGame;

} // namespace Plat
