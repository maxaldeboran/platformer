#include "level.h"

#include "game.h"

namespace Plat {

void Level::Update(float dt) {
	for (auto &actor : actors) {
		actor->Update(dt);
	}

	for (auto &solid : solids) {
		solid->Update(dt);
	}

	actors.remove_if([](std::shared_ptr<Actor> &a){ return a->ShouldDelete(); });
	solids.remove_if([](std::shared_ptr<Solid> &s){ return s->ShouldDelete(); });
}

void Level::Draw(void) {
	for (auto &bgLayer : bgLayers) {
		DrawTexture(bgLayer.texture, 0, 0, WHITE);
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
