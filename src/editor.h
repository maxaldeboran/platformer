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
		OpenLevel,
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

		constexpr Vector2 GetPosition(void) {
			Vector2 result{};
			switch (type) {
			case ObjectType::Solid:
				result.x = solid->position.x;
				result.y = solid->position.y;
				break;
			case ObjectType::Actor:
				result.x = actor->position.x;
				result.y = actor->position.y;
				break;
			case ObjectType::None:
				break;
			}
			return result;
		}

		constexpr void SetPosition(Vector2 pos) {
			switch (type) {
			case ObjectType::Solid:
				solid->position.x = pos.x;
				solid->position.y = pos.y;
				break;
			case ObjectType::Actor:
				actor->position.x = pos.x;
				actor->position.y = pos.y;
				break;
			case ObjectType::None:
				break;
			}
		}

		constexpr void DeleteSelf(void) {
			switch (type) {
			case ObjectType::Solid:
				solid->DeleteSelf();
				break;
			case ObjectType::Actor:
				actor->DeleteSelf();
				break;
			case ObjectType::None:
				break;
			}
		}
	};

	const char *GetModeText(void);
	Object GetObjectAtPoint(IVector2 point);

	EditorMode mode = EditorMode::MoveView;
	bool snapToGrid = true;
	Object selectedObject{};
	TileOptions tileOptions{};

	Vector2 cameraPosition{};

	Vector2 leftClickPosition{};
	Vector2 cameraPosAtLeftClick{};
	Vector2 objectPosAtLeftClick{};
	std::string levelToOpen = "";
	bool moveCamera = false;
	bool moveObject = false;
};

} // namespace Plat

#endif // PLAT_EDITOR_H_
