#include "editor.h"

#include "game.h"

static void DoTextInput(std::string &text) {
	int charPressed = 0;
	while ((charPressed = GetCharPressed())) {
		if (charPressed >= '!' && charPressed <= '~') {
			text.push_back(charPressed);
		}
	}
	if (IsKeyPressed(KEY_BACKSPACE) && !text.empty()) {
		text.pop_back();
	}
}

namespace Plat {

static void DrawTextOutline(const char *text, int x, int y, int size, Color color, Color outlineColor) {
	for (int dx = -1; dx <= 1; dx++) {
		for (int dy = -1; dy <= 1; dy++) {
			if (dx == 0 && dy == 0) {
				continue;
			}
			DrawText(text, x + dx, y + dy, size, outlineColor);
		}
	}
	DrawText(text, x, y, size, color);
}

const char *Editor::GetModeText(void) {
	switch (mode) {
		case EditorMode::MoveView:         return "Move view";
		case EditorMode::MoveObjects:      return "Move objects";
		case EditorMode::DeleteObjects:    return "Delete objects";
		case EditorMode::MoveCameraBounds: return "Set camera bounds";
		case EditorMode::AddTiles:         return "Place tiles";
		case EditorMode::EditTileSet:      return "Set tile set";
		case EditorMode::OpenLevel:        return "Open level";
	}

	return "?";
}

Editor::Object Editor::GetObjectAtPoint(IVector2 point) {
	Object result{};

	std::shared_ptr<Solid> solid = gGame->level.GetSolidAtPoint(point);
	if (solid != nullptr) {
		result.type = ObjectType::Solid;
		result.solid = solid;
		return result;
	}

	std::shared_ptr<Actor> actor = gGame->level.GetActorAtPoint(point);
	if (actor != nullptr) {
		result.type = ObjectType::Actor;
		result.actor = actor;
		return result;
	}

	return result;
}

void Editor::Update(float dt) {
	(void)dt;

	if (mode == EditorMode::EditTileSet) {
		DoTextInput(tileOptions.tileSet);
		if (IsKeyPressed(KEY_ENTER)) {
			mode = EditorMode::AddTiles;
		}
		return;
	}

	if (mode == EditorMode::OpenLevel) {
		DoTextInput(levelToOpen);
		if (IsKeyPressed(KEY_ENTER)) {
			gGame->level.LoadFromFile(levelToOpen);
			mode = EditorMode::MoveView;
		}
		return;
	}

	Vector2 mousePosition = (1.0 / gGame->GetScale()) * (GetMousePosition() - gGame->GetPosition());
	mousePosition.x = (int)mousePosition.x;
	mousePosition.y = (int)mousePosition.y;

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		leftClickPosition = mousePosition;
	}

	Vector2 mouseDeltaSinceLeftClick = mousePosition - leftClickPosition;

	int snapMode = (mode == EditorMode::MoveObjects || mode == EditorMode::MoveCameraBounds || mode == EditorMode::AddTiles);
	if (snapMode && snapToGrid) {
		mouseDeltaSinceLeftClick.x -= ((int)mouseDeltaSinceLeftClick.x % 32 + 32) % 32;
		mouseDeltaSinceLeftClick.y -= ((int)mouseDeltaSinceLeftClick.y % 32 + 32) % 32;
	}

	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || mode != EditorMode::MoveView) {
		moveCamera = false;
	}
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || mode != EditorMode::MoveObjects) {
		moveObject = false;
	}

	switch (mode) {
	case EditorMode::MoveView:
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			cameraPosAtLeftClick = cameraPosition;
			moveCamera = true;
		}
		if (moveCamera) {
			cameraPosition = cameraPosAtLeftClick - mouseDeltaSinceLeftClick;
		}
		break;
	case EditorMode::MoveObjects:
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			Vector2 leftClickWorldPos = leftClickPosition + cameraPosition;
			IVector2 pos{};
			pos.x = leftClickWorldPos.x;
			pos.y = leftClickWorldPos.y;
			selectedObject = GetObjectAtPoint(pos);
			if (selectedObject.type != ObjectType::None) {
				moveObject = true;
			}
			objectPosAtLeftClick = selectedObject.GetPosition();
		}
		if (moveObject) {
			Vector2 pos = objectPosAtLeftClick + mouseDeltaSinceLeftClick;
			selectedObject.SetPosition(pos);
		}
		break;
	case EditorMode::DeleteObjects:
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			Vector2 leftClickWorldPos = leftClickPosition + cameraPosition;
			IVector2 pos{};
			pos.x = leftClickWorldPos.x;
			pos.y = leftClickWorldPos.y;
			selectedObject = GetObjectAtPoint(pos);
			selectedObject.DeleteSelf();
		}
		break;
	case EditorMode::AddTiles:
		{
			int scroll = GetMouseWheelMove();
			tileOptions.tileId -= scroll;
		}
		if (tileOptions.tileId < 0) {
			tileOptions.tileId = 0;
		}
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			Vector2 leftClickWorldPos = leftClickPosition + cameraPosition;
			if (snapToGrid) {
				leftClickWorldPos.x -= ((int)leftClickWorldPos.x % 32 + 32) % 32;
				leftClickWorldPos.y -= ((int)leftClickWorldPos.y % 32 + 32) % 32;
			}
			IVector2 pos{};
			pos.x = leftClickWorldPos.x;
			pos.y = leftClickWorldPos.y;
			Object overlappingObject = GetObjectAtPoint(pos);
			if (overlappingObject.type == ObjectType::None) {
				gGame->level.AddGroundTile(pos, tileOptions.tileSet, tileOptions.tileId);
			}
		}
		break;
	case EditorMode::MoveCameraBounds:
		{
			Vector2 mouseWorldPos = mousePosition + cameraPosition;
			if (snapToGrid) {
				mouseWorldPos.x -= ((int)mouseWorldPos.x % 32 + 32) % 32;
				mouseWorldPos.y -= ((int)mouseWorldPos.y % 32 + 32) % 32;
			}
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
				if (mouseWorldPos.x < gGame->level.cameraBounds.hi.x) {
					gGame->level.cameraBounds.lo.x = mouseWorldPos.x;
				} else {
					gGame->level.cameraBounds.lo.x = gGame->level.cameraBounds.hi.x;
				}
				if (mouseWorldPos.y < gGame->level.cameraBounds.hi.y) {
					gGame->level.cameraBounds.lo.y = mouseWorldPos.y;
				} else {
					gGame->level.cameraBounds.lo.y = gGame->level.cameraBounds.hi.y;
				}
			}
			if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && !IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
				if (mouseWorldPos.x - 1 > gGame->level.cameraBounds.lo.x) {
					gGame->level.cameraBounds.hi.x = mouseWorldPos.x - 1;
				} else {
					gGame->level.cameraBounds.hi.x = gGame->level.cameraBounds.lo.x;
				}
				if (mouseWorldPos.y - 1 > gGame->level.cameraBounds.lo.y) {
					gGame->level.cameraBounds.hi.y = mouseWorldPos.y - 1;
				} else {
					gGame->level.cameraBounds.hi.y = gGame->level.cameraBounds.lo.y;
				}
			}
		}
		break;
	case EditorMode::EditTileSet:
	case EditorMode::OpenLevel:
		break;
	}

	if (IsKeyPressed(KEY_ONE)) {
		mode = EditorMode::MoveView;
	}
	if (IsKeyPressed(KEY_TWO)) {
		mode = EditorMode::MoveObjects;
	}
	if (IsKeyPressed(KEY_THREE)) {
		mode = EditorMode::AddTiles;
	}
	if (IsKeyPressed(KEY_FOUR)) {
		mode = EditorMode::MoveCameraBounds;
	}
	if (IsKeyPressed(KEY_T)) {
		mode = EditorMode::EditTileSet;
	}
	if (IsKeyPressed(KEY_X)) {
		mode = EditorMode::DeleteObjects;
	}
	if (IsKeyPressed(KEY_O)) {
		levelToOpen = "";
		mode = EditorMode::OpenLevel;
	}

	if (IsKeyPressed(KEY_A)) {
		snapToGrid = !snapToGrid;
	}
	if (IsKeyPressed(KEY_S)) {
		if (gGame->level.loadedLevel != "") {
			gGame->level.StoreInFile(gGame->level.loadedLevel);
		}
	}

	gGame->level.DeletionPass();
}

void Editor::Draw(void) {
	ClearBackground(DARKGRAY);

	int cellSize = 32;
	int xlow = (-(int)cameraPosition.x % cellSize + cellSize) % cellSize;
	int ylow = (-(int)cameraPosition.y % cellSize + cellSize) % cellSize;

	for (int x = xlow; x < Game::WIDTH; x += cellSize) {
		DrawLine(x, 0, x, Game::HEIGHT - 1, LIGHTGRAY);
	}

	for (int y = ylow; y < Game::HEIGHT; y += cellSize) {
		DrawLine(0, y, Game::WIDTH - 1, y, LIGHTGRAY);
	}

	gGame->level.DrawObjects(cameraPosition);
	gGame->level.DrawDebugBoxes(cameraPosition);

	int line = 0;
	int lh = 13;
	DrawTextOutline(TextFormat("-* Level: [%s] *-", gGame->level.loadedLevel.c_str()), 5, 5+(line++)*lh, 10, WHITE, BLACK);
	if (mode == EditorMode::OpenLevel) {
		DrawTextOutline(TextFormat("Level to open: [%s]", levelToOpen.c_str()), 5, 5+(line++)*lh, 10, WHITE, BLACK);
	}
	if (mode == EditorMode::MoveObjects
			|| mode == EditorMode::MoveCameraBounds
			|| mode == EditorMode::AddTiles) {
		DrawTextOutline(TextFormat("Snapping: %s", snapToGrid ? "on" : "off"), 5, 5+(line++)*lh, 10, WHITE, BLACK);
	}
	if (mode == EditorMode::AddTiles || mode == EditorMode::EditTileSet) {
		DrawTextOutline(TextFormat("Tile set: [%s]", tileOptions.tileSet.c_str()), 5, 5+(line++)*lh, 10, WHITE, BLACK);
	}
	if (mode == EditorMode::AddTiles) {
		DrawTextOutline(TextFormat("Tile ID: %i", tileOptions.tileId), 5, 5+(line++)*lh, 10, WHITE, BLACK);
	}

	Vector2 mousePosition = (1.0 / gGame->GetScale()) * (GetMousePosition() - gGame->GetPosition());
	mousePosition.x = (int)mousePosition.x;
	mousePosition.y = (int)mousePosition.y;
	mousePosition += cameraPosition;

	const char *bottomText = TextFormat("-* %s *- | x: %i, y: %i", GetModeText(), (int)mousePosition.x, (int)mousePosition.y);
	DrawTextOutline(bottomText, 5, Game::HEIGHT - 15, 10, WHITE, BLACK);
}

} // namespace Plat
