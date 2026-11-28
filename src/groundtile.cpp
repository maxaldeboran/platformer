#include "groundtile.h"

#include "globals.h"

namespace Plat {

GroundTile::GroundTile(IVector2 pos, std::string tileSet, int tileId)
{
	position = pos;
	hitbox.hi = {31, 31};
	tilesTexture = gGame->resman.GetTexture("tilesets/" + tileSet);

	float tileStep = (float)tilesTexture.width / 4;
	source.x = tileStep * (tileId % 4);
	source.y = tileStep * (tileId / 4);
	source.width = tileStep;
	source.height = tileStep;
}

void GroundTile::Draw(void)
{
	Rectangle dest{};
	dest.x = position.x;
	dest.y = position.y;
	dest.width = 32;
	dest.height = 32;
	DrawTexturePro(tilesTexture, source, dest, Vector2{}, 0.0f, WHITE);
}

} //namespace Plat
