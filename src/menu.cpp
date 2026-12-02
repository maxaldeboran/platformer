#include "menu.h"

#include <raylib.h>

#include "game.h"

namespace Plat {

void Menu::LoadTitleScreen(void) {
	items.clear();

	items.emplace_back("Play", "play");
	items.emplace_back("Quit", "quit");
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

	if (IsKeyPressed(KEY_J) && !items[selectedItem].disabled) {
		HandleCommand(items[selectedItem].command);
	}
}

void Menu::Draw(void) {

	DrawText("This should be the menu", 20, 10, 10, WHITE);

	int itemCount = items.size();
	for (int i = 0; i < itemCount; i++) {
		Color color = WHITE;
		if (items[i].disabled) {
			color = LIGHTGRAY;
		}
		DrawText(items[i].text.c_str(), 20, 30 + 10 * i, 10, color);
	}
	DrawText(">", 10, 30 + 10 * selectedItem, 10, WHITE);
}

void Menu::HandleCommand(std::string_view cmd) {
	if (cmd.starts_with("play")) {
		gGame->level.GenerateTestLevel();
		gGame->scene = Game::Scene::Level;
	} else if (cmd.starts_with("quit")) {
		gGame->quit = true;
	}
}

} // namespace Plat
