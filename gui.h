#pragma once
#include <Windows.h>
#include <string>
#include <vector>

//DO NOT, I REPEAT DO NOT CHANGE DISPLACEMENT TO 0
const int TITLE_Y = 3, DISPLACEMENT = 2, THEME_LAYERS = 3, THEME_LAYERS_FILE = 5, THEMES_MAX_SLOTS = 8, MAX_SCOREBOARD_SLOTS = 10;


typedef void (*function)();
struct Options
{
	std::string text;
	function action;
	bool run;
};


typedef std::vector<WORD> (*f2)(struct Themes**, std::vector<WORD>, bool, bool);
struct Themes
{
	std::string text;
	f2 action;
	bool run;
};

//THEMES
std::vector<WORD> create_theme_menu(struct Themes* options[], std::vector<WORD> theme_vector, bool created, bool nothings);
void remove_theme(struct Themes* options[], int current_y_coord, bool* run, bool* selected, std::vector<WORD> theme_vector);

//MENUS
void menu(struct Options* selectables, int size);
void theme_menu(struct Themes* samples[], int size);
std::vector<WORD> remove_theme_menu(struct Themes* options[], std::vector<WORD> theme_vector, bool blank, bool exist);

//WINDOWS
void login_window(std::vector<WORD> theme_vector);
void show_scoreboard();
void help_screen();