#include "resman.h"

namespace Plat {

Texture2D ResMan::GetTexture(std::string name)
{
	if (!EnsureTextureLoaded(name)) {
		return Texture2D{};
	}

	return textures[textureIndexMap[name]];
}

Font ResMan::GetFont(std::string name, int baseSize)
{
	if (!EnsureFontLoaded(name, baseSize)) {
		return Font{};
	}

	return fonts[fontIndexMap[name]];
}

bool ResMan::EnsureTextureLoaded(std::string name)
{
	if (textureIndexMap.contains(name)) {
		return true;
	}

	std::string path = "resources/textures/" + name + ".png";
	Texture2D texture = LoadTexture(path.c_str());
	int index = textures.size();
	textures.push_back(texture);
	textureIndexMap[name] = index;

	return true;
}

bool ResMan::EnsureFontLoaded(std::string name, int baseSize)
{
	if (fontIndexMap.contains(name)) {
		return true;
	}

	std::string path = "resources/fonts/" + name + ".ttf";
	Font font = LoadFontEx(path.c_str(), baseSize, NULL, 0);
	int index = fonts.size();
	fonts.push_back(font);
	fontIndexMap[name] = index;

	return true;
}

} // namespace Plat
