#include "level.h"

#include <fstream>
#include <cmath>
#include <cstring>
#include <string_view>
#include <sstream>

#include "pugixml.hpp"

#include "game.h"
#include "player.h"

namespace Plat {

std::string BackgroundLayer::AsXml(void) {
	std::string text = "";
	text = text + "<bglayer";
	text = text + " name=\"" + name + "\"";
	text = text + " parallaxFactor=\"" + std::to_string(parallaxFactor.x) + " " + std::to_string(parallaxFactor.y) + "\"";
	text = text + " loopX=\"" + (loopX ? "1" : "0") + "\"";
	text = text + " loopY=\"" + (loopY ? "1" : "0") + "\"";
	text = text + "/>";
	return text;
}

bool Level::LoadFromFile(std::string levelName) {
	Clear();

	loadedLevel = levelName;

	if (levelName == "") {
		isLoadedSuccessfully = false;
		return false;
	}

	std::string filename = "resources/levels/" + levelName + ".xml";

	pugi::xml_document doc;
	pugi::xml_parse_result result = doc.load_file(filename.c_str());
	if (!result) {
		TraceLog(LOG_ERROR, "LEVEL: [%s] XML error while loading: %s", levelName, result.description());
		isLoadedSuccessfully = false;
		return false;
	}

	pugi::xml_node topNode = doc.first_child();

	if (strcmp(topNode.name(), "level") != 0) {
		TraceLog(LOG_ERROR, "LEVEL: [%s] Top level node is not `level'", levelName, result.description());
		isLoadedSuccessfully = false;
		return false;
	}

	std::istringstream strStream;

	pugi::xml_attribute cameraBoundsAttr = topNode.attribute("cameraBounds");

	if (!cameraBoundsAttr) {
		TraceLog(LOG_WARNING, "LEVEL: [%s] camera bounds not set", levelName);
	} else {
		std::istringstream strStream = std::istringstream(cameraBoundsAttr.value());
		strStream >> cameraBounds.lo.x >> cameraBounds.lo.y
			>> cameraBounds.hi.x >> cameraBounds.hi.y;
	}

	for (pugi::xml_node node = topNode.first_child(); node; node = node.next_sibling()) {
		std::string_view name = node.name();
		if (name == "bglayer") {
			std::string name = node.attribute("name").as_string("");
			Vector2 parallaxFactor{};
			strStream = std::istringstream(node.attribute("parallaxFactor").as_string("0 0"));
			strStream >> parallaxFactor.x >> parallaxFactor.y;
			bool loopX = node.attribute("loopX").as_int(0);
			bool loopY = node.attribute("loopY").as_int(0);
			AddBackgroundLayer(name, parallaxFactor, loopX, loopY);
		} else if (name == "groundtile") {
			IVector2 position{};
			strStream = std::istringstream(node.attribute("position").as_string("0 0"));
			strStream >> position.x >> position.y;
			std::string tileSet = node.attribute("tileSet").as_string("default");
			int tileId = node.attribute("tileId").as_int(0);
			AddGroundTile(position, tileSet, tileId);
		} else if (name == "player") {
			IVector2 position{};
			strStream = std::istringstream(node.attribute("position").as_string("0 0"));
			strStream >> position.x >> position.y;
			actors.push_back(std::make_shared<Player>(IVector2{100, 100}));
		}
	}

	isLoadedSuccessfully = false;
	return false;
}

bool Level::StoreInFile(std::string levelName) {
	std::string filepath = "resources/levels/" + levelName + ".xml";
	std::ofstream f(filepath);

	if (!f.is_open()) {
		return false;
	}

	f << "<level";
	f << " cameraBounds=\"" << cameraBounds.lo.x << " " << cameraBounds.lo.y
		<< " " << cameraBounds.hi.x << " " << cameraBounds.hi.y << "\"";
	f << ">" << "\n";

	for (auto layer : bgLayers) {
		f << "\t" << layer.AsXml() << "\n";
	}

	for (auto solid : solids) {
		std::string text = solid->AsXml();
		if (!text.empty()) {
			f << "\t" << text << "\n";
		}
	}

	for (auto actor : actors) {
		std::string text = actor->AsXml();
		if (!text.empty()) {
			f << "\t" << text << "\n";
		}
	}

	f << "</level>\n";

	if (!f.fail()) {
		loadedLevel = levelName;
	}

	return f.fail();
}

void Level::Clear(void) {
	actors.clear();
	solids.clear();

	bgLayers.clear();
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

	cameraBounds = { {0, Game::HEIGHT - tileHeight * 32}, {tileWidth * 32 - 1, Game::HEIGHT - 1} };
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

	StoreInFile("test");
}

void Level::AddGroundTile(IVector2 pos, std::string tileSet, int tileId) {
	solids.push_back(std::make_shared<GroundTile>(pos, tileSet, tileId));
}

void Level::AddBackgroundLayer(std::string bg, Vector2 parallaxFactor, bool loopX, bool loopY)
{
	BackgroundLayer bgLayer{};

	bgLayer.texture = gGame->resman.GetTexture("backgrounds/" + bg);
	bgLayer.parallaxFactor = parallaxFactor;
	bgLayer.loopX = loopX;
	bgLayer.loopY = loopY;
	bgLayer.name = bg;

	bgLayers.push_back(bgLayer);
}

std::shared_ptr<Actor> Level::GetActorAtPoint(IVector2 point) {
	Aabb pointAabb = { point, point };
	for (auto actor : actors) {
		if (AabbsOverlap(actor->GetHitboxTranslated(), pointAabb)) {
			return actor;
		}
	}
	return nullptr;
}

std::shared_ptr<Solid> Level::GetSolidAtPoint(IVector2 point) {
	Aabb pointAabb = { point, point };
	for (auto solid : solids) {
		if (AabbsOverlap(solid->GetHitboxTranslated(), pointAabb)) {
			return solid;
		}
	}
	return nullptr;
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

	cameraPosition.x = gGame->playerPosition.x - Game::WIDTH / 2;
	cameraPosition.y = gGame->playerPosition.y - Game::HEIGHT / 2 - 16;

	Aabb camPosLimits = cameraBounds;
	camPosLimits.hi -= IVector2{Game::WIDTH, Game::HEIGHT};
	cameraPosition.x = fmaxf(camPosLimits.lo.x, fminf(cameraPosition.x, camPosLimits.hi.x));
	cameraPosition.y = fmaxf(camPosLimits.lo.y, fminf(cameraPosition.y, camPosLimits.hi.y));
}

void Level::DeletionPass(void) {
	actors.remove_if([](std::shared_ptr<Actor> &a){ return a->ShouldDelete(); });
	solids.remove_if([](std::shared_ptr<Solid> &s){ return s->ShouldDelete(); });
}

void Level::Draw(void) {
	Level::DrawBackgrounds(cameraPosition);
	Level::DrawObjects(cameraPosition);
	if (gGame->drawDebugBoxes) {
		Level::DrawDebugBoxes(cameraPosition);
	}
}

void Level::DrawBackgrounds(Vector2 camPos) {
	for (const auto &bgLayer : bgLayers) {
		float scrollX = camPos.x * bgLayer.parallaxFactor.x;
		float scrollY = camPos.y * bgLayer.parallaxFactor.y;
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
}

void Level::DrawObjects(Vector2 camPos) {
	Camera2D camera{};
	camera.target = {camPos.x, camPos.y};
	camera.zoom = 1.0f;

	BeginMode2D(camera);
	for (auto &actor : actors) {
		actor->Draw();
	}

	for (auto &solid : solids) {
		solid->Draw();
	}
	EndMode2D();
}

void Level::DrawDebugBoxes(Vector2 camPos) {
	Camera2D camera{};
	camera.target = {camPos.x, camPos.y};
	camera.zoom = 1.0f;

	BeginMode2D(camera);
	for (auto &actor : actors) {
		Rectangle rec = actor->GetHitboxTranslated().AsRec();
		DrawRectangleLinesEx(rec, 1.0f, RED);
	}

	for (auto &solid : solids) {
		Rectangle rec = solid->GetHitboxTranslated().AsRec();
		DrawRectangleLinesEx(rec, 1.0f, BLUE);
		DrawRectangleLinesEx(gGame->level.cameraBounds.AsRec(), 1, MAGENTA);
	}
	EndMode2D();
}

} // namespace Plat
