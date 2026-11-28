#include <cmath>
#include <vector>

#include <raylib.h>

#include "actor.h"
#include "game.h"
#include "player.h"
#include "solid.h"
#include "groundtile.h"
#include "util.h"

int main(void)
{
	using namespace Plat;

	gGame = new Game;
	int status = gGame->Run();
	delete gGame;

	return status;
}
