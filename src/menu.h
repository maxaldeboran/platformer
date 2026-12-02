#ifndef PLAT_MENU_H_
#define PLAT_MENU_H_

#include <string>
#include <string_view>
#include <vector>

namespace Plat {

class Menu {
public:
	void LoadMainMenu(void);
	void LoadPauseMenu(void);

	void Reset(void);
	void Update(float dt);
	void Draw(void);
private:
	struct Item {
		std::string text = "";
		std::string command = "";
		bool disabled = false;

		constexpr Item(std::string text_ = "", std::string command_ = "", bool disabled_ = false) {
			text = text_;
			command = command_;
			disabled = disabled_;
		}
	};

	int selectedItem = 0;
	std::vector<Item> items;

	void HandleCommand(std::string_view cmd);
};

} // namespace Plat

#endif // PLAT_MENU_H_
