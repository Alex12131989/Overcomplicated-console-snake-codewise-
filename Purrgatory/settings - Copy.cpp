#include "sw.h"
#include "gui.h"

int get_current_theme()
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Themes/current_theme.txt";
	std::fstream previous_theme_file(working_path, std::ios::in);
	std::string theme_str;
	int theme, size = 0;

	//IN CASE SOME CLEVER DUDE WAS TWEAKING WITH THEME FILES
	try
	{
		std::getline(previous_theme_file, theme_str);
		theme = std::stoi(theme_str);
		previous_theme_file.close();

		
		std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
		working_path /= "Themes/themes.txt";
		std::fstream theme_file(working_path, std::ios::in);
		while (std::getline(theme_file, theme_str))
			size++;
		if (theme > size / THEME_LAYERS_FILE)
			throw std::exception();
	}
	catch (...)
	{
		previous_theme_file.close();
		std::fstream correct_to_be_theme_file(working_path, std::ios::out);
		correct_to_be_theme_file << 1;
		theme = 1;
		correct_to_be_theme_file.close();
	}

	return theme;
}

std::vector<WORD> get_current_theme_vector(std::vector<WORD> all_themes)
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Themes/themes.txt";
	std::vector<WORD> theme_vector;
	std::string line;
	std::fstream theme_file_read(working_path, std::ios::in);
	int current_theme = get_current_theme();
	for (int i = 0; i < (current_theme - 1) * THEME_LAYERS_FILE; i++)
		getline(theme_file_read, line);
	for (int i = 0; i < THEME_LAYERS; i++)
	{
		getline(theme_file_read, line);
		theme_vector.push_back(std::stoi(line));
	}
	theme_file_read.close();
	return theme_vector;
}

std::vector<WORD> get_all_theme_codes()
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Themes";
	std::experimental::filesystem::create_directories(working_path);

	working_path /= "themes.txt";
	//DO NOT MOVE theme_file_write, OTHEWISE IT WON'T CREATE NEW ONE IF IT DOESN'T EXIST
	std::fstream theme_file_write(working_path, std::ios::out | std::ios::app);
	std::fstream theme_file_read(working_path, std::ios::in);
	std::string line;
	bool pulled_themes = false;
	int tc_size, counter = 0;
	std::vector<WORD> theme_codes;
	while (std::getline(theme_file_read, line))
	{
		counter++;
		WORD temp = static_cast<WORD>(std::stoi(line));
		theme_codes.push_back(temp);
		pulled_themes = true;
		if (counter % THEME_LAYERS == 0)
			for (int i = 0; i < THEME_LAYERS_FILE - THEME_LAYERS; i++)
				std::getline(theme_file_read, line);
	}
	theme_file_read.close();

	if (!pulled_themes)
	{
		theme_codes.push_back(0*16);		//BG:    black
		theme_codes.push_back(15);			//FG:    white
		theme_codes.push_back(4);			//2ndFG: red

		theme_codes.push_back(15*16);		//BG:    white
		theme_codes.push_back(0);			//FG:    white
		theme_codes.push_back(4);			//2ndFG: red

		theme_codes.push_back(1*16);		//BG:    blue
		theme_codes.push_back(4);			//FG:    red
		theme_codes.push_back(4);			//2ndFG: red (FOR NOW)

		theme_codes.push_back(8*16);		//BG:    gray
		theme_codes.push_back(10);			//FG:    light green
		theme_codes.push_back(6);			//2ndFG: yellow

		for (int i = 0; i < theme_codes.size(); i++)
		{
			theme_file_write << theme_codes[i] << std::endl;
			if ((i + 1) % THEME_LAYERS == 0)
				for (int j = 0; j < THEME_LAYERS_FILE - THEME_LAYERS; j++)
					theme_file_write << "-------------------------------------\n";
		}
	}
	theme_file_write.close();
	return theme_codes;
}

std::vector<WORD> empty_function(struct Themes* options[], std::vector<WORD> a, bool b, bool c)
{
	std::vector<WORD> empty_vector;
	return empty_vector;
}

void save_current_theme(int* theme)
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Themes/current_theme.txt";

	std::fstream current_theme_file(working_path, std::ios::out);
	current_theme_file << *theme;
	current_theme_file.close();
}

void save_theme_externally(std::vector<WORD> theme_vector)
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Themes/themes.txt";

	std::fstream theme_file(working_path, std::ios::out | std::ios::app);
	for (auto theme : theme_vector)
		theme_file << theme << std::endl;
	std::vector<WORD> all_themes = get_all_theme_codes();
	for (int i = 0; i < THEME_LAYERS_FILE - THEME_LAYERS; i++)
		theme_file << "-------------------------------------\n";

	theme_file.close();
}

void pick_theme()
{
	std::vector<int> middle_coords = get_middle_xy();
	std::vector<WORD> custom_theme, theme_codes = get_all_theme_codes();
	const int OFFSET = 4;
	struct Themes* ThemesSlots[THEMES_MAX_SLOTS+2];
	for (int i = 0; i < THEMES_MAX_SLOTS + 2; i++)
		ThemesSlots[i] = new Themes;

	std::string opts = "SAMPLE";

	for (int i = 0; i < theme_codes.size() / THEME_LAYERS; i++)
	{
		centrilize_text(middle_coords[0], middle_coords[1] + i*DISPLACEMENT+OFFSET, opts.size(),
			THEMES_MAX_SLOTS, DISPLACEMENT);
		ThemesSlots[i]->text = opts + " " + std::to_string(i+1);
		ThemesSlots[i]->action = set_theme;
		ThemesSlots[i]->run = true;
	}
	if (theme_codes.size() / THEME_LAYERS < THEMES_MAX_SLOTS)
	{
		centrilize_text(middle_coords[0], middle_coords[1] + theme_codes.size() / THEME_LAYERS * DISPLACEMENT + OFFSET, opts.size(),
			THEMES_MAX_SLOTS, DISPLACEMENT);

		ThemesSlots[theme_codes.size() / THEME_LAYERS]->text = "+ ADD A THEME";
		ThemesSlots[theme_codes.size() / THEME_LAYERS]->action = create_theme_menu;
		ThemesSlots[theme_codes.size() / THEME_LAYERS]->run = true;
	}
	else
	{
		centrilize_text(middle_coords[0], middle_coords[1] + theme_codes.size() / THEME_LAYERS * DISPLACEMENT + OFFSET, opts.size(),
			THEMES_MAX_SLOTS, DISPLACEMENT);

		ThemesSlots[theme_codes.size() / THEME_LAYERS]->text = "- REMOVE A THEME";
		ThemesSlots[theme_codes.size() / THEME_LAYERS]->action = remove_theme_menu;
		ThemesSlots[theme_codes.size() / THEME_LAYERS]->run = true;
	}

	ThemesSlots[theme_codes.size() / THEME_LAYERS + 1]->text = "BACK";
	ThemesSlots[theme_codes.size() / THEME_LAYERS + 1]->action = empty_function;
	ThemesSlots[theme_codes.size() / THEME_LAYERS + 1]->run = false;

	theme_menu(ThemesSlots, theme_codes.size() / THEME_LAYERS + 2);
}

std::vector<WORD> create_theme()
{
	std::vector<std::string> pallette;
	pallette.push_back("BLACK");        pallette.push_back("BLUE");
	pallette.push_back("GREEN");        pallette.push_back("CYAN");
	pallette.push_back("RE-E-E-ED");    pallette.push_back("MAGENTA");
	pallette.push_back("YELLOW/BROWN"); pallette.push_back("LIGHT GRAY");
	pallette.push_back("DARK GRAY");    pallette.push_back("LIGHT BLUE");
	pallette.push_back("LIGHT GREEN");  pallette.push_back("LIGHT CYAN");
	pallette.push_back("LIGHT RED");    pallette.push_back("LIGHT MAGENTA");
	pallette.push_back("LIGHT YELLOW"); pallette.push_back("WHITE");
}

void remove_theme(struct Themes* options[], int current_y_coord, bool* run, bool* selected, std::vector<WORD> theme_vector)
{
	int size = THEMES_MAX_SLOTS + 2;
	std::vector<int> middle_coords = get_middle_xy();
	int picked_theme = (current_y_coord - middle_coords[1]) / DISPLACEMENT;
	if (picked_theme < THEMES_MAX_SLOTS)
	{
		for (int i = picked_theme; i < size - 1; i++)
		{
			options[i]->run = options[i + 1]->run;
			if (i < THEMES_MAX_SLOTS - 1)
				options[i]->action = options[i + 1]->action;
			else if (options[i + 1]->text == "- REMOVE A THEME")
			{
				options[i]->text = "+ ADD A THEME";
				options[i]->action = create_theme_menu;
			}
			else
			{
				options[i]->text = options[i + 1]->text;
				options[i]->action = options[i + 1]->action;
			}
		}

		std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
		std::experimental::filesystem::path temp_working_path = std::experimental::filesystem::current_path();
		working_path /= "Themes/themes.txt";
		temp_working_path /= "Themes/temp.txt";
		std::fstream original_file(working_path, std::ios::in);
		std::fstream new_file(temp_working_path, std::ios::out);

		std::string temp_str;
		for (int i = 0; i < picked_theme * THEME_LAYERS_FILE; i++)
		{
			getline(original_file, temp_str);
			new_file << temp_str << std::endl;
		}
		for (int i = 0; i < THEME_LAYERS_FILE; i++)
			getline(original_file, temp_str);
		while (getline(original_file, temp_str))
			new_file << temp_str << std::endl;
		original_file.close();
		new_file.close();

		remove(working_path);
		rename(temp_working_path, working_path);

		delete options[size - 1];
		*run = false;	//I WANT TO DELETE ONLY ONE THEME, NO JUDGING

		bool make_invisible = false;
		set_theme(NULL, theme_vector, &make_invisible, false);
	}
	else if (options[picked_theme]->text == "BACK" || options[picked_theme]->text == "- REMOVE A THEME")
	{
		bool make_invisible = false;
		set_theme(NULL, theme_vector, &make_invisible, true);
		*run = false;
	}
	*selected = false;
}