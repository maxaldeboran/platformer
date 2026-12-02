#include "level.h"

#include <cmath>

#include "pugixml.hpp"

#include "game.h"
#include "player.h"

namespace Plat {

void Level::Clear(void) {
	actors.clear();
	solids.clear();

	bgLayers.clear();
	bgSprites.clear();
	cameraBounds = {{0, 0}, {0, 0}};
	cameraPosition = {0, 0};
	gravity = {0, 288*5}; /* reference constant acceleration */
	wind = {0, 0}; /* reference constant velocity */
}

void Level::GenerateTestLevel(void)
{
	Clear();

	int tileWidth = 80;
	int tileHeight = 9;

	cameraBounds = { {0, Game::HEIGHT - tileHeight * 32}, {tileWidth * 32, Game::HEIGHT} };
	actors.push_back(std::make_shared<Player>(IVector2{100, 100}));

	AddBackgroundLayer("level1-0");
	AddBackgroundLayer("level1-1", Vector2{1.0f / 9.0f, 1.0f / 9.0f});
	AddBackgroundLayer("level1-2", Vector2{1.0f / 6.0f, 1.0f / 6.0f});
	AddBackgroundLayer("level1-3", Vector2{1.0f / 3.0f, 1.0f / 3.0f});

	// AddBackgroundLayer("tutorialloc0");
	// AddBackgroundLayer("tutorialloc1", Vector2{1.0f / 9.0f, 1.0f / 9.0f});
	// AddBackgroundLayer("tutorialloc2", Vector2{1.0f / 6.0f, 1.0f / 6.0f});

	/* ground */
	for (int i = 0; i < tileWidth; i++) {
		AddGroundTile({32 * i, 224}, "level1", 1);
		AddGroundTile({32 * i, 256}, "level1", 2);
	}

	/* off camera vertical borders */
	for (int i = 0; i < tileHeight + 10; i++) {
		AddGroundTile({-32,            256 - i * 32}, "level1", 0);
		AddGroundTile({tileWidth * 32, 256 - i * 32}, "level1", 0);
	}
}

void Level::AddGroundTile(IVector2 pos, std::string tileSet, int tileId) {
	solids.push_back(std::make_shared<GroundTile>(pos, tileSet, tileId));
}

void Level::AddBgTile(IVector2 pos, std::string tileSet, int tileId) {
	Sprite s{};
	s.texture = gGame->resman.GetTexture("tilesets/" + tileSet);

	float tileStep = (float)s.texture.width / 4;
	s.source.x = tileStep * (tileId % 4);
	s.source.y = tileStep * (tileId / 4);
	s.source.width = tileStep;
	s.source.height = tileStep;

	s.dest.x = pos.x;
	s.dest.y = pos.y;
	s.dest.width = 32;
	s.dest.height = 32;

	AddBgSprite(s);
}

void Level::AddBgSprite(Sprite spr)
{
	bgSprites.push_back(spr);
}

void Level::AddBackgroundLayer(std::string bg, Vector2 parallaxFactor, bool loopX, bool loopY)
{
	BackgroundLayer bgLayer{};
	bgLayer.texture = gGame->resman.GetTexture("backgrounds/" + bg);
	bgLayer.parallaxFactor = parallaxFactor;
	bgLayer.loopX = loopX;
	bgLayer.loopY = loopY;
	bgLayers.push_back(bgLayer);
}

void Level::Update(float dt) {
	if (IsKeyPressed(KEY_ESCAPE)) {
		gGame->menu.LoadPauseMenu();
		gGame->scene = Game::Scene::PauseMenu;
	}

	for (auto &actor : actors) {
		actor->Update(dt);
	}

	for (auto &solid : solids) {
		solid->Update(dt);
	}

	actors.remove_if([](std::shared_ptr<Actor> &a){ return a->ShouldDelete(); });
	solids.remove_if([](std::shared_ptr<Solid> &s){ return s->ShouldDelete(); });

	cameraPosition.x = gGame->playerPosition.x - Game::WIDTH / 2;
	cameraPosition.y = gGame->playerPosition.y - Game::HEIGHT / 2 - 16;

	Aabb camPosLimits = cameraBounds;
	camPosLimits.hi -= IVector2{Game::WIDTH, Game::HEIGHT};
	cameraPosition.x = fmaxf(camPosLimits.lo.x, fminf(cameraPosition.x, camPosLimits.hi.x));
	cameraPosition.y = fmaxf(camPosLimits.lo.y, fminf(cameraPosition.y, camPosLimits.hi.y));
}

void Level::Draw(void) {
	for (const auto &bgLayer : bgLayers) {
		float scrollX = cameraPosition.x * bgLayer.parallaxFactor.x;
		float scrollY = cameraPosition.y * bgLayer.parallaxFactor.y;
		int loopX = 0;
		int loopY = 0;

		if (bgLayer.loopX) {
			loopX = floorf(scrollX / bgLayer.texture.width);
		}

		if (bgLayer.loopY) {
			loopY = floorf(scrollY / bgLayer.texture.height);
		}

		int n = bgLayer.loopX ? 2 : 1;
		int m = bgLayer.loopY ? 2 : 1;

		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				float x = -scrollX + bgLayer.texture.width * (loopX + i);
				float y = -scrollY + bgLayer.texture.height * (loopY + j);

				DrawTexture(bgLayer.texture, x, y, WHITE);
			}
		}
	}

	for (const auto &sprite : bgSprites) {
		DrawTexturePro(sprite.texture, sprite.source, sprite.dest, Vector2{}, 0.0f, WHITE);
	}

	Camera2D camera{};
	camera.target = {cameraPosition.x, cameraPosition.y};
	camera.zoom = 1.0f;

	BeginMode2D(camera);
	for (auto &actor : actors) {
		actor->Draw();
	}

	for (auto &solid : solids) {
		solid->Draw();
	}

	if (gGame->drawDebugBoxes) {
		for (auto &actor : actors) {
			Rectangle rec = actor->GetHitboxTranslated().AsRec();
			DrawRectangleLinesEx(rec, 1.0f, RED);
		}

		for (auto &solid : solids) {
			Rectangle rec = solid->GetHitboxTranslated().AsRec();
			DrawRectangleLinesEx(rec, 1.0f, BLUE);
		}
	}
	EndMode2D();
}

} // namespace Plat
