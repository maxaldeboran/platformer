#include "game.h"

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
