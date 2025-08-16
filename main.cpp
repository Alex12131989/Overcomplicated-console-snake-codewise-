#include "sw.h"
#include "gui.h"

void exit()
{

}

void settings()
{
	const int SETTINGS_OPTIONS = 4;
	struct Options Settings[SETTINGS_OPTIONS] =
	{
		"THEME", pick_theme, true,
		"DIFFICULTY", choose_difficulty_menu, true,
		"HELP", help_screen, true,
		"BACK", exit, false
	};

	menu(Settings, SETTINGS_OPTIONS);
}

int main(void)
{
	const int MENU_SIZE = 4;
	std::vector<WORD> all_themes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_themes);
	set_theme(NULL, current_theme, false, true);

	login_window(current_theme);

	struct Options MainMenu[MENU_SIZE] =
	{
		"PLAY", play, true,
		"SCOREBOARD", show_scoreboard, true,
		"SETTINGS", settings, true,
		"EXIT", exit, false
	};

	menu(MainMenu, MENU_SIZE);
	return 0;
}
