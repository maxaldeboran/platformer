#include "level.h"

#include <cmath>

#include "game.h"

namespace Plat {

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

	AddSprite(s);
}

void Level::AddSprite(Sprite spr)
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
