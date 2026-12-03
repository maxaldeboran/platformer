#include "editor.h"

#include "game.h"

namespace Plat {

void Editor::Update(float dt) {
	(void)dt;

	Vector2 mousePosition = (1.0 / gGame->GetScale()) * GetMousePosition();
	mousePosition.x = (int)mousePosition.x;
	mousePosition.y = (int)mousePosition.y;

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		clickPosition = mousePosition;
		cameraPosAtClick = cameraPosition;
	}

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
		cameraPosition = cameraPosAtClick - mousePosition + clickPosition;
	}
}

void Editor::Draw(void) {
	ClearBackground(DARKGRAY);

	int cellSize = 32;
	int xlow = -((int)cameraPosition.x % cellSize);
	int ylow = -((int)cameraPosition.y % cellSize);

	for (int x = xlow; x < Game::WIDTH; x += cellSize) {
		DrawLine(x, 0, x, Game::HEIGHT - 1, LIGHTGRAY);
	}

	for (int y = ylow; y <Game::HEIGHT; y += cellSize) {
		DrawLine(0, y, Game::WIDTH - 1, y, LIGHTGRAY);
	}

	gGame->level.DrawObjects(cameraPosition);
	gGame->level.DrawDebugBoxes(cameraPosition);
}

} // namespace Plat
