#ifndef PLAT_GROUNDTILE_H_
#define PLAT_GROUNDTILE_H_

#include <string>

#include "solid.h"

namespace Plat {

class GroundTile : public Solid {
public:
	GroundTile(IVector2 position, std::string tileSet = "default", int tileId = 0);
	void Draw(void) override;
	std::string AsXml(void) override;

private:
	Texture tilesTexture{};
	std::string tileSet = "default";
	int tileId = 0;
	Rectangle source{};
};

} // namespace Plat

#endif // PLAT_GROUNDTILE_H_
