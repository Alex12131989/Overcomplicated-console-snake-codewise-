#include "sw.h"


//CONSOLE CURSOR MANIPULATION
void cursor_visibility(int option)
{
	system("cls");
	CONSOLE_CURSOR_INFO ccInfo;
	ccInfo.bVisible = option;
	ccInfo.dwSize = 13;
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorInfo(wHnd, &ccInfo);
}

std::vector<int> get_middle_xy()
{
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleScreenBufferInfo(wHnd, &csbi);

	std::vector<int> middle_coords;
	middle_coords.push_back((csbi.srWindow.Right - csbi.srWindow.Left + 1) / 2);	//x
	middle_coords.push_back((csbi.srWindow.Bottom - csbi.srWindow.Top + 1) / 2);	//y

	return middle_coords;
}

void set_cursor_pos(int x, int y)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y };

	SetConsoleCursorPosition(wHnd, pos);
}

void centrilize_text(int central_x, int central_y, int text_size, int struct_size, int displacement)
{
	set_cursor_pos(central_x - text_size / 2, central_y - struct_size * displacement / 2);
}

//KEYBOARD ACTIONS
void get_key_pressed_navigation(int* current_y, int* current_x, int min_y, int max_y, int min_x, int max_x, int change, bool* pressed_enter)
{
	int key_code;
	if (_kbhit())
	{
		key_code = _getch();
		switch (key_code)
		{
		case 72:
			//ARROW UP
			if (*current_y - change >= min_y)
			{
				*current_y -= change;
				system("cls");
			}
			break;
		case 80:
			//ARROW DOWN
			if (*current_y + change <= max_y)
			{
				*current_y += change;
				system("cls");
			}
			break;
		case 75:
			//ARROW LEFT
			if (*current_x - change >= min_x)
			{
				*current_x -= change;
				system("cls");
			}
			break;
		case 77:
			//ARROW RIGHT
			if (*current_x + change <= max_x)
			{
				*current_x += change;
				system("cls");
			}
			break;
		case 13:
			//ENTER
			*pressed_enter = true;
			break;
		case 27:
			//ESC
			std::vector<WORD> all_theme_codes = get_all_theme_codes();
			bool make_invisible = false;
			set_theme(NULL, get_current_theme_vector(all_theme_codes), &make_invisible, true);
			system("cls");
			std::cout << "PROGRAM TERMINATED";

			make_invisible = !make_invisible;
			set_theme(NULL, get_current_theme_vector(all_theme_codes), &make_invisible, true);
			exit(0);
			break;
		}
	}
}

//DIFFICULTY
int get_current_difficulty()
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Players/current_player.txt";

	std::ifstream current_player_file(working_path);
	std::string line;
	std::getline(current_player_file, line);
	int pos = line.find(" ", 0);
	int difficulty = std::stoi(line.substr(pos + 1));
	return difficulty;
}

void change_current_difficulty(int difficulty)
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Players/current_player.txt";

	std::ifstream read_current_player_file(working_path);
	std::string line;
	std::getline(read_current_player_file, line);
	read_current_player_file.close();

	int pos = line.find(" ", 0);
	line = line.substr(0, pos);
	line += " " + std::to_string(difficulty);

	std::ofstream rewrite_current_player_file(working_path);
	rewrite_current_player_file << line;
	rewrite_current_player_file.close();

}

//THEME
std::vector<WORD> set_theme(struct Themes* options[], std::vector<WORD> theme_vector, bool make_invisible, bool ordinary_fg)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	if (make_invisible)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[0] / 16);
	else if (ordinary_fg)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
	else if (!ordinary_fg)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[2]);
	return theme_vector;
}
