#ifndef PLAT_EDITOR_H_
#define PLAT_EDITOR_H_

#include <raylib.h>

namespace Plat {

class Editor {
public:
	void Update(float dt);
	void Draw(void);

private:
	Vector2 cameraPosition{};
	Vector2 clickPosition{};
	Vector2 cameraPosAtClick{};
};

} // namespace Plat

#endif // PLAT_EDITOR_H_
