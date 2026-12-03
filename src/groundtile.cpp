#include "groundtile.h"

#include "game.h"

namespace Plat {

GroundTile::GroundTile(IVector2 pos, std::string set, int id)
{
	position = pos;
	hitbox.hi = {31, 31};
	tileSet = set;
	tileId = id;

	tilesTexture = gGame->resman.GetTexture("tilesets/" + set);

	float tileStep = (float)tilesTexture.width / 4;
	source.x = tileStep * (id % 4);
	source.y = tileStep * (id / 4);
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

std::string GroundTile::AsXml(void) {
	std::string text = "";
	text = text + "<groundtile";
	text = text + " position=\"" + std::to_string(position.x) + " " + std::to_string(position.y) + "\"";
	text = text + " tileSet=\"" + tileSet + "\"";
	text = text + " tileId=\"" + std::to_string(tileId) + "\"";
	text = text + "/>";
	return text;
}

} //namespace Plat
