#include "gui.h"
#include "sw.h"

//GUI
void hower_option(int central_x, int central_y, int struct_size, int displacement, std::string text, int type)
{
	int found_pallette_color_code = -1;
	std::string selection_text;
	std::vector<WORD> all_themes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_themes);

	std::vector<std::string> pallette;
	pallette.push_back("BLACK");				pallette.push_back("DARK BLUE");
	pallette.push_back("DARK GREEN");			pallette.push_back("DARK CYAN");
	pallette.push_back("RE-E-E-ED");			pallette.push_back("DARK MAGENTA");
	pallette.push_back("GOLD");					pallette.push_back("GRAY");
	pallette.push_back("DARK GRAY");			pallette.push_back("BLUE");
	pallette.push_back("GREEN");				pallette.push_back("CYAN");
	pallette.push_back("PINK");					pallette.push_back("MAGENTA");
	pallette.push_back("YELLOW");				pallette.push_back("WHITE");

	if (type == 0)
		selection_text = ">  <";
	else if (type == 1 || type == 2)
		selection_text = "<  >";

	centrilize_text(central_x, central_y, text.size() + selection_text.size(), struct_size, displacement);

	for (int i = 0; i < pallette.size(); i++)
		if (text == pallette[i])
			found_pallette_color_code = i;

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
	else if (found_pallette_color_code != -1)
	{
		HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
		if (found_pallette_color_code * 16 == current_theme[0])
			SetConsoleTextAttribute(wHnd, found_pallette_color_code + current_theme[1] * 16);
		else
			SetConsoleTextAttribute(wHnd, found_pallette_color_code + current_theme[0]);
		std::cout << selection_text.substr(0, selection_text.size() / 2) << text << selection_text.substr(selection_text.size() / 2);
	}
	else
		std::cout << selection_text.substr(0, selection_text.size() / 2) << text << selection_text.substr(selection_text.size() / 2);

	if (type == 2)
		set_theme(NULL, current_theme, false, true);
}

void menu(struct Options* selectables, int size)
{
	cursor_visibility(0);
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
			cursor_visibility(0);
			selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].action();
			system("cls");
			cursor_visibility(0);
		}

		if (!selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].run && selected)
		{
			running = false;
			std::vector<WORD> all_theme_codes = get_all_theme_codes(), current_theme = get_current_theme_vector(all_theme_codes);
			bool make_invisible = true;
			if (selectables[(current_y_coord - middle_coords[1]) / DISPLACEMENT].text == "EXIT")
				set_theme(NULL, current_theme, true, true); 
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
			system("cls");
			cursor_visibility(0);
			//-2 because exit and create new theme options
			if ((current_y_coord - middle_coords[1]) / DISPLACEMENT + 1 <= size - 2)
			{
				theme = (current_y_coord - middle_coords[1]) / DISPLACEMENT + 1;
				save_current_theme(theme);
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
					current_theme = get_current_theme_vector(get_all_theme_codes());
					set_theme(NULL, current_theme, false, true);
				}
			system("cls");
			cursor_visibility(0);
		}
		selected = false;
	}
}

std::vector<WORD> create_theme_menu(struct Themes* options[], std::vector<WORD> theme_vector, bool created, bool nothing)
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	std::vector<int> mid_coords = get_middle_xy(), easter_egg = { 0, 1 };
	std::vector<WORD> all_themes = get_all_theme_codes(), stack_movement = { 0, 0, 0, 0};
	std::vector<std::vector<int>> current_colors = { {0}, {0, 0, 0, 0} };
	std::vector<std::string> title;
	std::string limit = "...";
	const int DISPLAY_COLORS = 3;
	int rows = 3;

	std::vector<std::string> pallette;
	pallette.push_back("BLACK");				pallette.push_back("DARK BLUE");
	pallette.push_back("DARK GREEN");			pallette.push_back("DARK CYAN");
	pallette.push_back("RE-E-E-ED");			pallette.push_back("DARK MAGENTA");
	pallette.push_back("GOLD");					pallette.push_back("GRAY");
	pallette.push_back("DARK GRAY");			pallette.push_back("BLUE");
	pallette.push_back("GREEN");				pallette.push_back("CYAN");
	pallette.push_back("PINK");					pallette.push_back("MAGENTA");
	pallette.push_back("YELLOW");				pallette.push_back("WHITE");

	title.push_back("CUSTOMIZE A THEME");
	title.push_back("BACKGROUND");
	title.push_back("FOREGROUND");
	title.push_back("SECOND FOREGROUND");
	title.push_back("CONFIRM");

	bool run = true, satisfied = false, checked_already_exist = false, already_exist = false, changed = true;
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
				SetConsoleTextAttribute(wHnd, static_cast<WORD>(current_colors[1][0]) + 1 + theme_vector[1] * 16);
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
			checked_already_exist = false;
			already_exist = false;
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

		//SAMPLE
		if (stack_movement[0] != current_colors[1][0] || stack_movement[1] != current_colors[1][1] || stack_movement[2] != current_colors[1][2] ||
			stack_movement[3] != current_colors[0][0])
		{
			changed = true;
			stack_movement[0] = current_colors[1][0];
			stack_movement[1] = current_colors[1][1];
			stack_movement[2] = current_colors[1][2];
			stack_movement[3] = current_colors[0][0];
		}
		if (changed)
		{
			centrilize_text(mid_coords[0], mid_coords[1] + DISPLACEMENT, 16, 0, 0);
			std::cout << "THEME PREVIEW";
			std::vector<WORD> custom_theme = { static_cast<WORD>(current_colors[1][0] * 16), static_cast<WORD>(current_colors[1][1]),
			static_cast<WORD>(current_colors[1][2]) };
			set_theme(NULL, custom_theme, false, true);
			for (int i = mid_coords[1] + 2 * DISPLACEMENT; i < mid_coords[1] + 5 * DISPLACEMENT; i++)
			{
				set_cursor_pos(mid_coords[0] * 0.5, i);
				for (int j = mid_coords[0] * 0.5; j < mid_coords[0] * 1.5; j++)
					std::cout << " ";
			}
			centrilize_text(mid_coords[0], mid_coords[1] + 3 * DISPLACEMENT, 16, 0, 0);
			std::cout << "FIRST FOREGROUND";

			set_theme(NULL, custom_theme, false, false);
			centrilize_text(mid_coords[0], mid_coords[1] + 4 * DISPLACEMENT, 17, 0, 0);
			std::cout << "SECOND FOREGROUND";

			set_theme(NULL, theme_vector, false, true);

			changed = false;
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
						if (current_colors[1][0] * 16 == all_themes[i * THEME_LAYERS] && current_colors[1][1] == all_themes[i * THEME_LAYERS + 1] && 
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
	save_theme_externally(picked_colors);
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

//SCOREBOARD
void login_window(std::vector<WORD> theme_vector)
{
	bool entered, passed = false;
	char ch;
	std::string player_name;
	std::vector<int> mid_coords = get_middle_xy(), enter_field_sides = { static_cast<int>(mid_coords[0] * 0.75), static_cast<int>(mid_coords[0] * 1.25),
		mid_coords[1] - DISPLACEMENT, mid_coords[1] + DISPLACEMENT };
	const int MAX_NAME_LENGTH = (enter_field_sides[1] - enter_field_sides[0]) * 0.75;

	while (!passed)
	{
		entered = false;
		system("cls");
		centrilize_text(mid_coords[0], mid_coords[1] - 2 * DISPLACEMENT, 17, 0, 0);
		std::cout << "ENTER YOUR NAME:";

		//ENTER FIELD BOX
		for (int i = enter_field_sides[2]; i <= enter_field_sides[3]; i++)
		{
			set_cursor_pos(enter_field_sides[0], i);
			if (i == enter_field_sides[2] || i == enter_field_sides[3])
				for (int j = enter_field_sides[0]; j < enter_field_sides[1]; j++)
					std::cout << "-";
			else
			{
				std::cout << "|";
				set_cursor_pos(enter_field_sides[1], i);
				std::cout << "|";
			}
		}

		set_cursor_pos(mid_coords[0] - MAX_NAME_LENGTH / 2, (enter_field_sides[2] + enter_field_sides[3]) / 2);
		std::cout << player_name;

		while (!entered)
		{
			ch = _getch();

			if (ch == '\r')
			{
				entered = true;
				passed = true;
			}
			else if (ch == '\b' && player_name.size())
			{
				//TO CLEAR THE SCREEN FROM "NAME TOO LONG" MESSAGE
				if (player_name.size() == MAX_NAME_LENGTH)
					entered = true;
				player_name.resize(player_name.size() - 1);
				set_cursor_pos(mid_coords[0] - MAX_NAME_LENGTH / 2 + player_name.size(), (enter_field_sides[2] + enter_field_sides[3]) / 2);
				std::cout << " ";
				set_cursor_pos(mid_coords[0] - MAX_NAME_LENGTH / 2 + player_name.size(), (enter_field_sides[2] + enter_field_sides[3]) / 2);
			}
			else if (ch >= '0' && ch <= '9' || ch >= 'a' && ch <= 'z' || ch >= 'A' && ch <= 'Z')
			{
				if (player_name.size() < MAX_NAME_LENGTH)
				{
					set_cursor_pos(mid_coords[0] - MAX_NAME_LENGTH / 2 + player_name.size(), (enter_field_sides[2] + enter_field_sides[3]) / 2);
					std::cout << ch;
					player_name += ch;
				}
				else
				{
					set_theme(NULL, theme_vector, false, false);
					centrilize_text(mid_coords[0], enter_field_sides[3] + DISPLACEMENT, 41, 0, 0);
					std::cout << "NAME MAX CHARACTER LIMIT HAS BEEN REACHED";
					set_theme(NULL, theme_vector, false, true);
				}
			}
		}
	}
	login(player_name);
}

void show_scoreboard()
{
	int separator_size;
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Players/history.txt";
	std::ifstream players_file(working_path);
	std::string pulled_string;
	std::vector<std::string> players_names, players_scores_str_v, players_time_registration;
	std::vector<int> players_scores, players_difficulties, mid_coords = get_middle_xy();
	std::vector<WORD> current_theme = get_current_theme_vector(get_all_theme_codes());

	for(int i = 0; std::getline(players_file, pulled_string); i++)
	{
		int breakpos = pulled_string.find(" ", 0);
		players_names.push_back(pulled_string.substr(0, breakpos));

		breakpos = pulled_string.find(" ", players_names[i].length() + 1);

		players_scores_str_v.push_back(pulled_string.substr(players_names[i].length() + 1, breakpos - (players_names[i].length() + 1)));
		players_scores.push_back(std::stoi(players_scores_str_v[i]));

		breakpos = pulled_string.find(" ", players_names[i].length() + players_scores_str_v[i].length() + 2);

		players_time_registration.push_back(pulled_string.substr(players_names[i].length() + players_scores_str_v[i].length() + 2, 
			breakpos - (players_names[i].length() + players_scores_str_v[i].length() + 2)));

		players_difficulties.push_back(std::stoi(pulled_string.substr(breakpos + 1)));
	}
	players_file.close();

	//SORT THE SCORES IN HERE AND IN THE FILE
	if (players_names.size() > 1)
		sort_players(&players_names, &players_scores, &players_time_registration, &players_difficulties);
	std::ofstream sorted_players_file(working_path);
	for (int i = 0; i < players_names.size(); i++)
		sorted_players_file << players_names[i] << " " << players_scores[i] << " " << players_time_registration[i] << " " << players_difficulties[i] << std::endl;
	sorted_players_file.close();

	centrilize_text(mid_coords[0], TITLE_Y, 10, 0, 0);
	std::cout << "SCOREBOARD";

	if (players_names.size() >= 2)
		for (int i = 0; i < players_names.size() - 1; i++)
			separator_size = (std::max)(players_names[i].size(), players_names[i + 1].size());
	else if (players_names.size() == 1)
		separator_size = players_names[0].size();
	else
		separator_size = -1;

	if (separator_size > 0)
	{
		separator_size += mid_coords[0] * 0.5;
		std::string separator;
		for (int i = 0; i < separator_size; i++)
			separator += "-";
		centrilize_text(mid_coords[0], TITLE_Y + DISPLACEMENT, separator_size, 0, 0);
		std::cout << separator;
	}

	for (int i = 0; i < players_names.size() && i < MAX_SCOREBOARD_SLOTS; i++)
	{
		set_cursor_pos(mid_coords[0] - separator_size / 2, TITLE_Y + (i + 2) * DISPLACEMENT);
		std::cout << i + 1 << "." << players_names[i];

		std::string difficulty;
		switch (players_difficulties[i])
		{
		case 0:
			difficulty = "easy";
			break;
		case 1:
			difficulty = "normal";
			break;
		case 2:
			difficulty = "hard";
			break;
		case 3:
			difficulty = "insane";
			break;
		}
		set_cursor_pos(mid_coords[0] + separator_size / 2 - players_scores_str_v[i].length() - difficulty.length() - 3, TITLE_Y + (i + 2) * DISPLACEMENT);
		std::cout << "(";
		set_theme(NULL, current_theme, false, false);
		std::cout << difficulty;
		set_theme(NULL, current_theme, false, true);
		std::cout << ") " << players_scores[i];
	}

	set_cursor_pos(mid_coords[0] - 12, TITLE_Y + (players_names.size() + 2) * DISPLACEMENT);
	std::cout << "Press any key to go back";
	set_theme(NULL, current_theme, true, true);
	system("pause");
	set_theme(NULL, current_theme, false, true);

}

//DIFFICULTY
void choose_difficulty_menu()
{
	std::vector<int> mid_coords = get_middle_xy();
	std::vector<std::string> difficulties = { "easy", "normal", "hard", "insane" };
	int current_difficulty = get_current_difficulty(), current_y_pos = mid_coords[1] + current_difficulty* DISPLACEMENT, 
		current_x_pos = mid_coords[1];
	bool selected = false;
	while (!selected)
	{
		centrilize_text(mid_coords[0], TITLE_Y, 21, 0, 0);
		std::cout << "CHOOSE THE DIFFICULTY";

		for (int i = 0; i < 4; i++)
		{
			centrilize_text(mid_coords[0], mid_coords[1] + i * DISPLACEMENT, difficulties[i].length(), difficulties.size(), DISPLACEMENT);
			std::cout << difficulties[i];
		}

		get_key_pressed_navigation(&current_y_pos, &current_x_pos, mid_coords[1], mid_coords[1] + (difficulties.size() - 1) * DISPLACEMENT, 0, 0, DISPLACEMENT, 
			&selected);
		current_difficulty = (current_y_pos - mid_coords[1]) / DISPLACEMENT;

		hower_option(mid_coords[0], mid_coords[1] + current_difficulty * DISPLACEMENT, difficulties.size(), DISPLACEMENT, difficulties[current_difficulty], 0);
	}
	change_current_difficulty(current_difficulty);
}

//HELP
void help_screen()
{
	std::vector<int> mid_coords = get_middle_xy();
	//sorry for not reading from txt... idk how to centrilize some of the labels then
	//if you cringing reading this.. sorry, i didn't wanna spend an hour for this (or whatever, idk if I can write not
	//cringy help menu at all ._.
	centrilize_text(mid_coords[0], 0, 8, 0, 0);
	std::cout << "CONTROLS\n";
	std::cout << "	To control the movement of the snake use key arrows according to desired direction;\n";
	std::cout << "	To navigate the menu use key up/down key arrows (left/right in the theme creating window;\n";

	centrilize_text(mid_coords[0], 4, 8, 0, 0);
	std::cout << "GAMEPLAY\n";
	std::cout << "	The goal of the game is to eat as many apples as possible without bumping into yourself or the boarders...you know the drill\n";
	std::cout << "	To change the speed of the snake go to the difficulty menu and choose one of the available ones (note that will affect your position in the scoreboard)\n";
	std::cout << "	You can also change the theme of the application in the theme handling menu (keep in mind you can have up to " << THEMES_MAX_SLOTS << " at once, but you can also delete one of them once you reach the limit)\n";
	std::cout << "	By the way, you get into the scoreboard if you score any point, duh, so don't expect to get there with the score 0 (that actually would be quite embarrasing though if you ask me...YES YOU DID ASK)\n";
	std::cout << "\nIf you don't get anything let me know, but I feel like everything else if super intuitive, and I don't feel like explaing how to close the application...\n\n";
	system("pause");
}