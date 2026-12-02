#include "menu.h"

#include <raylib.h>

#include "game.h"

namespace Plat {

void Menu::Reset(void) {
	items.clear();
	selectedItem = 0;
}

void Menu::LoadMainMenu(void) {
	Reset();

	items.emplace_back("Play", "play");
	items.emplace_back("Quit", "quit");
}

void Menu::LoadPauseMenu(void) {
	Reset();

	items.emplace_back("Resume", "unpause");
	items.emplace_back("Main Menu", "mainmenu");
}

void Menu::Update(float dt) {
	(void)dt;

	int itemCount = items.size();

	if (itemCount < 0) {
		selectedItem = 0;
		return;
	}

	int sign = IsKeyPressed(KEY_S) - IsKeyPressed(KEY_W);

	if (sign != 0) {
		int startItem = selectedItem;
		do {
			selectedItem = ((selectedItem + sign) % itemCount + itemCount) % itemCount;
		} while (items[selectedItem].disabled && selectedItem != startItem);
	}

	if ((IsKeyPressed(KEY_J) || IsKeyPressed(KEY_ENTER)) && !items[selectedItem].disabled) {
		HandleCommand(items[selectedItem].command);
	}
}

void Menu::Draw(void) {
	Font font = gGame->resman.GetFont("old_style_11", 11);
	int itemCount = items.size();

	float em = font.baseSize; // font height
	float lh = (int)(1.5f * em); // line height
	float voff = (int)(0.5f * (lh - em) + 0.5f * (Game::HEIGHT - lh * itemCount)); // vertical offset

	if (gGame->scene == Game::Scene::MainMenu) {
		DrawTexture(gGame->resman.GetTexture("backgrounds/Menu"), 0, 0, WHITE);
		voff += (int)(0.14f * Game::HEIGHT);
	}

	for (int i = 0; i < itemCount; i++) {
		Color color = WHITE;
		if (items[i].disabled) {
			color = LIGHTGRAY;
		}
		Vector2 measure = MeasureTextEx(font, items[i].text.c_str(), em, 1.0f);
		float leftEdge = (int)(Game::WIDTH / 2.0f - 0.5f * measure.x);
		if (selectedItem == i) {
			DrawTextEx(font, ">", Vector2{leftEdge - em, voff + i*lh}, em, 1.0f, color);
		}
		DrawTextEx(font, items[i].text.c_str(), Vector2{leftEdge, voff + i*lh}, em, 1.0f, color);
	}
}

void Menu::HandleCommand(std::string_view cmd) {
	if (cmd.starts_with("play")) {
		gGame->level.GenerateTestLevel();
		gGame->scene = Game::Scene::Level;
	} else if (cmd.starts_with("quit")) {
		gGame->quit = true;
	} else if (cmd.starts_with("unpause")) {
		if (gGame->scene == Game::Scene::PauseMenu) {
			gGame->scene = Game::Scene::Level;
		}
	} else if (cmd.starts_with("mainmenu")) {
		LoadMainMenu();
		gGame->scene = Game::Scene::MainMenu;
	}
}

} // namespace Plat
