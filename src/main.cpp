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

	gGame->Init();
	gGame->Run();
	int status = gGame->Deinit();

	delete gGame;

	return status;
}
