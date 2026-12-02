#ifndef PLAT_RESMAN_H_
#define PLAT_RESMAN_H_

#include <string>
#include <map>
#include <vector>

#include <raylib.h>

namespace Plat {

class ResMan {
public:
	Texture2D GetTexture(std::string name);
	Font GetFont(std::string name, int BaseSize);

private:
	std::vector<Texture2D> textures{};
	std::map<std::string, int> textureIndexMap{};

	std::vector<Font> fonts{};
	std::map<std::string, int> fontIndexMap{};

	bool EnsureTextureLoaded(std::string name);
	bool EnsureFontLoaded(std::string name, int baseSize);
};

} // namespace Plat

#endif // PLAT_RESMAN_H_
