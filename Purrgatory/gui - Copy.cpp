#include "gui.h"
#include "sw.h"

//RAW SETTUPS + KEYBOARD ACTIONS
void cursor_visibility(int option)
{
	system("cls");
	CONSOLE_CURSOR_INFO ccInfo;
	ccInfo.bVisible = option;
	ccInfo.dwSize = 13;
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorInfo(wHnd, &ccInfo);
}

void get_key_pressed_navigation(int* current_y, int * current_x, int min_y, int max_y, int min_x, int max_x, int change, bool* pressed_enter)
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

//CONSOLE CURSOR POSITION MANIPULATION
std::vector<int> get_middle_xy()
{
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleScreenBufferInfo(wHnd, &csbi);

	std::vector<int> middle_coords;
	middle_coords.push_back((csbi.srWindow.Right - csbi.srWindow.Left + 1)/2);	//x
	middle_coords.push_back((csbi.srWindow.Bottom - csbi.srWindow.Top + 1)/2);	//y

	return middle_coords;
}

void set_console_cursor_pos(int x, int y)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y };

	SetConsoleCursorPosition(wHnd, pos);
}

void centrilize_text(int central_x, int central_y, int text_size, int struct_size, int displacement)
{
	set_console_cursor_pos(central_x - text_size / 2, central_y - struct_size * displacement / 2);
}

//GUI
void hower_option(int central_x, int central_y, int struct_size, int displacement, std::string text, int type)
{
	std::string selection_text;
	std::vector<WORD> all_themes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_themes);

	if (type == 0)
		selection_text = ">  <";
	else if (type == 1 || type == 2)
		selection_text = "<  >";

	centrilize_text(central_x, central_y, text.size() + selection_text.size(), struct_size, displacement);

	if (type == 2)
		set_theme(NULL, current_theme, false, false);

	if (text.find("SAMPLE") != std::string::npos)
	{
		HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
		std::cout << selection_text.substr(0, selection_text.size() / 2);

		SetConsoleTextAttribute(wHnd, all_themes[(std::stoi(std::string(1, text[7])) - 1) * THEME_LAYERS] +
			all_themes[((std::stoi(std::string(1, text[7])) - 1) * THEME_LAYERS) + 1]);
		std::cout << text.substr(0, 6);
		SetConsoleTextAttribute(wHnd, all_themes[(std::stoi(std::string(1, text[7])) - 1) * THEME_LAYERS] +
			all_themes[((std::stoi(std::string(1, text[7])) - 1) * THEME_LAYERS) + 2]);
		std::cout << text.substr(6);

		if (type == 2)
			set_theme(NULL, current_theme, false, false);
		else
			set_theme(NULL, current_theme, false, true);

		std::cout << selection_text.substr(selection_text.size() / 2);
	}
	else
		std::cout << selection_text.substr(0, selection_text.size() / 2) << text << selection_text.substr(selection_text.size() / 2);
	set_theme(NULL, current_theme, false, true);
}

void menu(struct Options* selectables, int size)
{
	std::vector<int> middle_coords = get_middle_xy();
	//current_x_coord is not prudent, just to avoid exception from key_pressed_nav funtion
	int current_y_coord = middle_coords[1], current_x_coord = middle_coords[0]; 
	bool running = true, selected = false;
	while (running)
	{
		for (int i = 0; i < size; i++)
		{
			centrilize_text(middle_coords[0], middle_coords[1] + i * DISPLACEMENT, selectables[i].text.size(), size, DISPLACEMENT);
			std::cout << selectables[i].text;
		}
		get_key_pressed_navigation(&current_y_coord, &current_x_coord, middle_coords[1], middle_coords[1] + (size - 1) * DISPLACEMENT, 0, 0, DISPLACEMENT, 
			&selected);
		hower_option(middle_coords[0], current_y_coord, size, DISPLACEMENT, selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].text, 0);
		
		if (selected)
		{
			system("cls");
			selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].action();
		}

		if (!selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].run && selected)
		{
			running = false;
			std::vector<WORD> all_theme_codes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_theme_codes);
			bool make_invisible = true;
			if (selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].text == "EXIT")
			{
			
				set_theme(NULL, current_theme, &make_invisible, true); //TODO add some goodbye message
			}
			else
			{
				make_invisible = false;
				set_theme(NULL, current_theme, &make_invisible, true);
			}
				
		}
		selected = false;
	}
}

//THEMES
void theme_menu(struct Themes* samples[], int size)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	std::vector<int> middle_coords = get_middle_xy();
	int current_y_coord = middle_coords[1], current_x_coord = middle_coords[0], theme = get_current_theme();
	std::vector<WORD> custom_theme, all_themes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_themes);
	std::string title = "THEMES";
	bool running = true, selected = false;
	while (running)
	{
		centrilize_text(middle_coords[0], TITLE_Y, title.size(), 0, 0);
		std::cout << title;

		all_themes = get_all_theme_codes();
		for (int i = 0; i < size; i++)
		{
			centrilize_text(middle_coords[0], middle_coords[1] + i * DISPLACEMENT, samples[i]->text.size(), size, DISPLACEMENT);
			if (i < size - 2)
			{
				SetConsoleTextAttribute(wHnd, all_themes[i * THEME_LAYERS] + all_themes[i * THEME_LAYERS + 1]);
				std::cout << samples[i]->text.substr(0, 6);
				SetConsoleTextAttribute(wHnd, all_themes[i * THEME_LAYERS] + all_themes[i * THEME_LAYERS + 2]);
				std::cout << samples[i]->text.substr(6);
				SetConsoleTextAttribute(wHnd, current_theme[0] + current_theme[1]);
			}
			else
				std::cout << samples[i]->text;
		}
		get_key_pressed_navigation(&current_y_coord, &current_x_coord, middle_coords[1], middle_coords[1] + (size - 1) * DISPLACEMENT, 0, 0,
			DISPLACEMENT, &selected);
		hower_option(middle_coords[0], current_y_coord, size, DISPLACEMENT, samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT]->text, 0);

		if (selected)
		{
			//-2 because exit and create new theme options
			if ((current_y_coord - middle_coords[1]) / DISPLACEMENT + 1 <= size - 2)
			{
				theme = (current_y_coord - middle_coords[1]) / DISPLACEMENT + 1;
				save_current_theme(&theme);
				current_theme = get_current_theme_vector(all_themes);
			}
			if (!samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT]->run)
				running = false;
			custom_theme = samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT]->action(samples, current_theme, false, true);
			if ((current_y_coord - middle_coords[1])/DISPLACEMENT)
				if (samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT]->text == "+ ADD A THEME")
				{
					if (size + 1 <= THEMES_MAX_SLOTS + 2)
					{
						save_theme_externally(custom_theme);
						samples[size] = new Themes;

						samples[size]->text = "BACK";
						samples[size]->action = empty_function;
						samples[size]->run = false;

						samples[size - 1]->text = "+ ADD A THEME";
						samples[size - 1]->action = create_theme_menu;
						samples[size - 1]->run = true;

						samples[size - 2]->text = "SAMPLE " + std::to_string(size - 1);
						samples[size - 2]->action = set_theme;
						samples[size - 2]->run = true;

						size++;

						if (size == THEMES_MAX_SLOTS + 2)
						{
							samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT + 1]->text = "- REMOVE A THEME";
							samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT + 1]->action = remove_theme_menu;
						}
						current_y_coord += DISPLACEMENT;
					}
				}
				else if (samples[(current_y_coord - middle_coords[1]) / DISPLACEMENT - 1]->text == "+ ADD A THEME")
				{
					size--;
					current_y_coord -= DISPLACEMENT;
				}
			system("cls");
		}

		
		selected = false;
	}
}

std::vector<WORD> set_theme(struct Themes* options[], std::vector<WORD> theme_vector, bool make_invisible, bool ordinary_fg)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	if (ordinary_fg)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
	else if (!ordinary_fg)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[2]);
	else if (make_invisible)
		SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[0]);
	else if (!make_invisible)
		system("cls");
	return theme_vector;
}

std::vector<WORD> create_theme_menu(struct Themes* options[], std::vector<WORD> theme_vector, bool created, bool nothing)
{
	system("cls");
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	std::vector<int> mid_coords = get_middle_xy(), easter_egg = { 0, 1 };
	std::vector<WORD> all_themes = get_all_theme_codes();
	std::vector<std::vector<int>> current_colors = { {0}, {0, 0, 0, 0} };
	std::vector<std::string> title;
	std::string limit = "...";
	const int DISPLAY_COLORS = 3;
	int rows = 3;

	std::vector<std::string> pallette;
	pallette.push_back("BLACK");        pallette.push_back("BLUE");          
	pallette.push_back("GREEN");        pallette.push_back("CYAN"); 
	pallette.push_back("RE-E-E-ED");    pallette.push_back("MAGENTA");       
	pallette.push_back("YELLOW/BROWN"); pallette.push_back("LIGHT GRAY"); 
	pallette.push_back("DARK GRAY");    pallette.push_back("LIGHT BLUE");    
	pallette.push_back("LIGHT GREEN");  pallette.push_back("LIGHT CYAN");
	pallette.push_back("LIGHT RED");    pallette.push_back("LIGHT MAGENTA"); 
	pallette.push_back("LIGHT YELLOW"); pallette.push_back("WHITE");

	title.push_back("CUSTOMIZE A THEME");
	title.push_back("BACKGROUND");
	title.push_back("FOREGROUND");
	title.push_back("SECOND FOREGROUND");
	title.push_back("CONFIRM");

	bool run = true, satisfied = false, checked_already_exist = false, already_exist = false;
	while (run)
	{
		centrilize_text(mid_coords[0], TITLE_Y, title[0].size(), 0, 0);
		std::cout << title[0];

		centrilize_text(mid_coords[0] * 0.25, TITLE_Y + 2 * DISPLACEMENT, title[1].size(), 0, 0);
		std::cout << title[1];

		centrilize_text(mid_coords[0] * 0.75, TITLE_Y + 2 * DISPLACEMENT, title[2].size(), 0, 0);
		std::cout << title[2];

		centrilize_text(mid_coords[0] * 1.25, TITLE_Y + 2 * DISPLACEMENT, title[3].size(), 0, 0);
		std::cout << title[3];

		centrilize_text(mid_coords[0] * 1.75, mid_coords[1], title[4].size(), DISPLAY_COLORS, DISPLACEMENT);
		std::cout << title[4];


		get_key_pressed_navigation(&current_colors[1][current_colors[0][0]], &current_colors[0][0], 0, 
			pallette.size() - 1, 0, 3, 1, &satisfied);

		//BG
		if (current_colors[0][0] == 0)
		{
			hower_option(mid_coords[0] * 0.25, TITLE_Y + 2 * DISPLACEMENT, 0, 0, title[1], 1);
			satisfied = false;
		}
		if (current_colors[1][0] == 0)
		{
			centrilize_text(mid_coords[0] * 0.25, mid_coords[1] - DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][0] - 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][0]) - 1 + theme_vector[1] * 16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][0]) - 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 0.25, mid_coords[1] - DISPLACEMENT, pallette[current_colors[1][0] - 1].size(), 
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][0] - 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}

		hower_option(mid_coords[0] * 0.25, mid_coords[1], DISPLAY_COLORS, DISPLACEMENT, pallette[current_colors[1][0]], 0);

		if (current_colors[1][0] == pallette.size() - 1)
		{
			centrilize_text(mid_coords[0] * 0.25, mid_coords[1] + DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][0] + 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][0]) + 1 + theme_vector[1]*16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][0]) + 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 0.25, mid_coords[1] + DISPLACEMENT, pallette[current_colors[1][0] + 1].size(),
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][0] + 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}
			
		//FG
		if (current_colors[0][0] == 1)
		{
			hower_option(mid_coords[0] * 0.75, TITLE_Y + 2 * DISPLACEMENT, 0, 0, title[2], 1);
			satisfied = false;
		}
		if (current_colors[1][1] == 0)
		{
			centrilize_text(mid_coords[0] * 0.75, mid_coords[1] - DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][1] - 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][1]) - 1 + theme_vector[1] * 16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][1]) - 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 0.75, mid_coords[1] - DISPLACEMENT, pallette[current_colors[1][1] - 1].size(),
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][1] - 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}

		hower_option(mid_coords[0] * 0.75, mid_coords[1], DISPLAY_COLORS, DISPLACEMENT, pallette[current_colors[1][1]], 0);

		if (current_colors[1][1] == pallette.size() - 1)
		{
			centrilize_text(mid_coords[0] * 0.75, mid_coords[1] + DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][1] + 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][1]) + 1 + theme_vector[1] * 16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][1]) + 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 0.75, mid_coords[1] + DISPLACEMENT, pallette[current_colors[1][1] + 1].size(), 
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][1] + 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}

			
		//2ndFG
		if (current_colors[0][0] == 2)
		{
			if (easter_egg[0])
			{
				easter_egg[1]++;
				easter_egg[0] = 0;
			}
			hower_option(mid_coords[0] * 1.25, TITLE_Y + 2 * DISPLACEMENT, 0, 0, title[3], 1);
			satisfied = false;
		}
		if (current_colors[1][2] == 0)
		{
			centrilize_text(mid_coords[0] * 1.25, mid_coords[1] - DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][2] - 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][2]) - 1 + theme_vector[1] * 16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][2]) - 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 1.25, mid_coords[1] - DISPLACEMENT, pallette[current_colors[1][2] - 1].size(),
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][2] - 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}

		hower_option(mid_coords[0] * 1.25, mid_coords[1], DISPLAY_COLORS, DISPLACEMENT, pallette[current_colors[1][2]], 0);

		if (current_colors[1][2] == pallette.size() - 1)
		{
			centrilize_text(mid_coords[0] * 1.25, mid_coords[1] + DISPLACEMENT, limit.size(), DISPLAY_COLORS, DISPLACEMENT);
			std::cout << limit;
		}
		else
		{
			if (current_colors[1][2] + 1 == theme_vector[0] / 16)
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][2]) + 1 + theme_vector[1] * 16);
			else
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][2]) + 1 + theme_vector[0]);

			centrilize_text(mid_coords[0] * 1.25, mid_coords[1] + DISPLACEMENT, pallette[current_colors[1][2] + 1].size(),
				DISPLAY_COLORS, DISPLACEMENT);
			std::cout << pallette[current_colors[1][2] + 1];
			SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[1]);
		}
		
		//CONFIRM SECTION
		if (current_colors[0][0] == 3)
		{
			hower_option(mid_coords[0] * 1.75, mid_coords[1], DISPLAY_COLORS, DISPLACEMENT, title[4], 1);
			if (satisfied)
			{ 
				if (!checked_already_exist)
				{
					for (int i = 0; i < all_themes.size() / THEME_LAYERS; i++)
						if (current_colors[1][0] == all_themes[i * THEME_LAYERS] && current_colors[1][1] == all_themes[i * THEME_LAYERS + 1] &&
							current_colors[1][2] == all_themes[i * THEME_LAYERS + 2])
							already_exist = true;
					checked_already_exist = true;
				}

				if (current_colors[1][0] != current_colors[1][1] && current_colors[1][0] != current_colors[1][2] && !already_exist)
					run = false;
				else
				{
					easter_egg[0] = 1;
					if (easter_egg[1] == 5)
					{
						centrilize_text(mid_coords[0], mid_coords[1] + DISPLACEMENT, 27, 0, 0);
						set_theme(NULL, theme_vector, false, false);
						std::cout << "DO YOU EVEN LISTEN TO ME???";
					}
					if (easter_egg[1] == 13)
					{
						centrilize_text(mid_coords[0], mid_coords[1] + DISPLACEMENT, 23, 0, 0);
						set_theme(NULL, theme_vector, false, false);
						std::cout << "What a fucking idiot...";
					}
					set_theme(NULL, theme_vector, false, false);

					if (already_exist)
					{
						centrilize_text(mid_coords[0], mid_coords[1], 62, 0, 0);
						std::cout << "You already have this exact theme. Change this one to proceed!";
					}
					else
					{
						centrilize_text(mid_coords[0], mid_coords[1], 89, 0, 0);
						std::cout << "You set background and one of the foreground colors the same value! Change it to proceed!";
					}
					set_theme(NULL, theme_vector, false, true);
				}
				}

		}
		
	}

	std::vector<WORD> picked_colors = { static_cast<WORD>(current_colors[1][0] * 16), static_cast<WORD>(current_colors[1][1]), 
		static_cast<WORD>(current_colors[1][2])};
	return picked_colors;
}

std::vector<WORD> remove_theme_menu(struct Themes* options[], std::vector<WORD> theme_vector, bool blank, bool exist)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	std::vector<int> middle_coords = get_middle_xy();
	std::vector<WORD> all_themes = get_all_theme_codes();
	std::string title = "CHOOSE THEME DO DELETE";
	int current_y_coord = middle_coords[1], size = THEMES_MAX_SLOTS + 2;
	bool selected = false, run = true;
	
	system("cls");
	while (run)
	{
		set_theme(NULL, theme_vector, false, false);
		centrilize_text(middle_coords[0], TITLE_Y, title.size(), 0, 0);
		std::cout << title;
		for (int i = 0; i < size; i++)
		{
			centrilize_text(middle_coords[0], middle_coords[1] + i * DISPLACEMENT, options[i]->text.size(), size, DISPLACEMENT);
			if (i < size - 2)
			{
				SetConsoleTextAttribute(wHnd, all_themes[i * THEME_LAYERS] + all_themes[i * THEME_LAYERS + 1]);
				std::cout << options[i]->text.substr(0, 6);
				SetConsoleTextAttribute(wHnd, all_themes[i * THEME_LAYERS] + all_themes[i * THEME_LAYERS + 2]);
				std::cout << options[i]->text.substr(6);
				SetConsoleTextAttribute(wHnd, theme_vector[0] + theme_vector[2]);
			}
			else
				std::cout << options[i]->text;
		}
		get_key_pressed_navigation(&current_y_coord, &middle_coords[0], middle_coords[1], middle_coords[1] + (size - 1) * DISPLACEMENT, 0, 0,
			DISPLACEMENT, &selected);
		hower_option(middle_coords[0], current_y_coord, size, DISPLACEMENT, options[(current_y_coord - middle_coords[1]) / DISPLACEMENT]->text, 2);
		
		if (selected)
			remove_theme(options, current_y_coord, &run, &selected, theme_vector);
	}
	return theme_vector;
}
