#ifndef PLAT_GAME_H_
#define PLAT_GAME_H_

#include <memory>
#include <vector>

#include "resman.h"
#include "solid.h"
#include "level.h"

namespace Plat {

class Game {
public:
	int Run(void);

	ResMan resman;
	Level level;
};

extern Game *gGame;

} // namespace Plat

#endif // PLAT_GAME_H_
