#ifndef PLAT_EDITOR_H_
#define PLAT_EDITOR_H_

#include <string>
#include <string_view>
#include <memory>
#include <raylib.h>

#include "solid.h"
#include "actor.h"

namespace Plat {

class Editor {
public:
	void Update(float dt);
	void Draw(void);

private:
	enum class EditorMode {
		MoveView = 0,
		MoveObjects,
		DeleteObjects,
		MoveCameraBounds,
		AddTiles,
		EditTileSet,
	};

	struct TileOptions {
		std::string tileSet = "default";
		int tileId = 0;
	};

	enum class ObjectType {
		None = 0,
		Solid,
		Actor,
	};

	struct Object {
		ObjectType type;
		std::shared_ptr<Solid> solid;
		std::shared_ptr<Actor> actor;
	};

	const char *GetModeText(void);

	EditorMode mode = EditorMode::MoveView;
	bool snapToGrid = false;
	Object selectedObject{};
	TileOptions tileOptions{};

	Vector2 cameraPosition{};

	Vector2 leftClickPosition{};
	Vector2 rightClickPosition{};
	Vector2 cameraPosAtLeftClick{};
	Vector2 cameraPosAtRightClick{};
};

} // namespace Plat

#endif // PLAT_EDITOR_H_
