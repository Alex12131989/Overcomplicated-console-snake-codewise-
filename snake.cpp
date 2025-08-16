#include "sw.h"

void pause(std::string text)
{
	std::vector<int> mid_coords = get_middle_xy();
	std::vector<WORD> theme = get_current_theme_vector(get_all_theme_codes());
	centrilize_text(mid_coords[0], mid_coords[1], text.length(), 0, 0);
	std::cout << text;

	set_theme(NULL, theme, true, true);
	system("pause");
	set_theme(NULL, theme, false, true);

	//TO ERASE THE PRESS ANY KEY MESSAGE
	centrilize_text(mid_coords[0], mid_coords[1], text.length(), 0, 0);
	for (int i = 0; i < text.length(); i++)
		std::cout << " ";
}

void clear_pos(int x, int y)
{
	set_cursor_pos(x, y);
	std::cout << " ";
}

int generate_random_number(int min, int max)
{
	std::random_device rand_dev_num;
	std::mt19937 gen(rand_dev_num());
	std::uniform_int_distribution<> range(min, max);
	int random_number = range(gen);
	return random_number;
}

class Field
{
public:
	std::vector<int> mid_coords = get_middle_xy(), active_field = { int(mid_coords[0] * 1.5), int(mid_coords[1] * 1.5) }, 
		zero_coords = { mid_coords[0] - active_field[0] / 2, mid_coords[1] - active_field[1] / 2 };
	Field() { draw(); }
private:
	void draw()
	{
		for (int i = 1; i < active_field[0]; i++)
		{
			set_cursor_pos(zero_coords[0] + i, zero_coords[1]);
			std::cout << "-";
			set_cursor_pos(zero_coords[0] + i, zero_coords[1] + active_field[1]);
			std::cout << "-";
		}
		for (int i = 1; i < active_field[1]; i++)
		{
			set_cursor_pos(zero_coords[0], zero_coords[1] + i);
			std::cout << "|";
			set_cursor_pos(zero_coords[0] + active_field[0], zero_coords[1] + i);
			std::cout << "|";
		}

	}
};


class Labels
{
public:
	std::atomic<int> time{ 0 };
	int difficulty = get_current_difficulty();

	Labels() : stop_flag(false)
	{
		draw_score_label(); 
		draw_difficulty_label(); 
		draw_time_label();
		worker = std::thread(&Labels::countdown, this);
	}
	~Labels() 
	{
		stop_flag = true;
		if (worker.joinable()) worker.join();
	}

	void update_score(int score)
	{
		set_cursor_pos(arena.zero_coords[0] + 4, floor(label_dimentions[1] / 2));
		std::cout << "Score: " << score;
	}

	void update_time()
	{
		int minutes = time.load() / 60, seconds = time.load() % 60;
		set_cursor_pos(arena.zero_coords[0] + arena.active_field[0] - label_dimentions[0] + 7, floor(label_dimentions[1] / 2));
		if (seconds < 10)
			std::cout << minutes << ":0" << seconds;
		else
			std::cout << minutes << ":" << seconds;
	}
private:
	Field arena;
	std::atomic<bool> stop_flag;
	std::thread worker;
	std::vector<int> label_dimentions = { 20, 3 };

	void draw_score_label()
	{
		for (int i = arena.zero_coords[0]; i < arena.zero_coords[0] + label_dimentions[0]; i++)
		{
			set_cursor_pos(i, label_dimentions[1]);
			std::cout << "=";
			set_cursor_pos(i, 0);
			std::cout << "=";
		}
		for (int i = 1; i < label_dimentions[1]; i++)
		{
			set_cursor_pos(arena.zero_coords[0], i);
			std::cout << "||";
			set_cursor_pos(arena.zero_coords[0] + label_dimentions[0] - 2, i);
			std::cout << "||";
		}
		set_cursor_pos(arena.zero_coords[0] + 4, floor(label_dimentions[1] / 2));
		std::cout << "Score: 0";
	}

	void draw_difficulty_label()
	{
		for (int i = arena.mid_coords[0] - label_dimentions[0] / 2; i < arena.mid_coords[0] + label_dimentions[0] / 2; i++)
		{
			set_cursor_pos(i, label_dimentions[1]);
			std::cout << "=";
			set_cursor_pos(i, 0);
			std::cout << "=";
		}
		for (int i = 1; i < label_dimentions[1]; i++)
		{
			set_cursor_pos(arena.mid_coords[0] - label_dimentions[0] / 2, i);
			std::cout << "||";
			set_cursor_pos(arena.mid_coords[0] + label_dimentions[0] / 2 - 2, i);
			std::cout << "||";
		}
		std::string difficulty_str;
		switch (difficulty)
		{
		case 0:
			difficulty_str = "easy";
			break;
		case 1:
			difficulty_str = "normal";
			break;
		case 2:
			difficulty_str = "hard";
			break;
		case 3:
			difficulty_str = "insane";
			break;
		default:
			difficulty_str = "CHEATER";
			break;
		}
		centrilize_text(arena.mid_coords[0], floor(label_dimentions[1] / 2), difficulty_str.length(), 0, 0);
		std::cout << difficulty_str;
	}

	void draw_time_label()
	{
		for (int i = arena.zero_coords[0] + arena.active_field[0]; 
			i > arena.zero_coords[0] + arena.active_field[0] - label_dimentions[0]; i--)
		{
			set_cursor_pos(i, label_dimentions[1]);
			std::cout << "=";
			set_cursor_pos(i, 0);
			std::cout << "=";
		}
		for (int i = 1; i < label_dimentions[1]; i++)
		{
			set_cursor_pos(arena.zero_coords[0] + arena.active_field[0] - 1, i);
			std::cout << "||";
			set_cursor_pos(arena.zero_coords[0] + arena.active_field[0] - label_dimentions[0] + 1, i);
			std::cout << "||";
		}
	}

	void countdown()
	{
		while (!stop_flag)
		{
			std::this_thread::sleep_for(std::chrono::seconds(1));
			++time;
		}
	}
};


class Snake
{
public:
	Field boundaries;
	int size = 5;
	std::vector<std::vector<int>> body;
	std::vector<int> mid_coords = get_middle_xy(), tail_node;
	Snake() { fill_body(mid_coords); }
	
	void draw()
	{
		for (int i = 0; i < body.size(); i++)
		{
			set_cursor_pos(body[i][0], body[i][1]);
			std::cout << "o";
		}
	}

	bool move()
	{
		if (!collided())
		{
			get_user_keyboard_input();
			tail_node = body[body.size() - 1];
			clear_pos(body[body.size() - 1][0], body[body.size() - 1][1]);
			for (int i = 0; i < body.size(); i++)
				switch (body[i][2])
				{
					//UP
				case 0:
					body[i][1] -= 1;
					break;
					//DOWN
				case 1:
					body[i][1] += 1;
					break;
					//LEFT
				case 2:
					body[i][0] -= 1;
					break;
					//RIGHT
				case 3:
					body[i][0] += 1;
					break;
				}

			for (int i = body.size() - 1; i > 0; i--)
				body[i][2] = body[i - 1][2];
			return true;
		}
		else 
			return false;
	}

	bool eated(std::vector<int> food_pos)
	{
		if (body[0][0] == food_pos[0] && body[0][1] == food_pos[1])
		{
			grow();
			return true;
		}
		else
			return false;
	}

private:
	void fill_body(std::vector<int> pos)
	{
		for (int i = 0; i < size; i++)
			{
			body.push_back({});
			//X
			body[i].push_back(pos[0]);
			//Y
			body[i].push_back(pos[1] + i);
			//DIRECTION
			body[i].push_back(0);
		}
	}

	bool collided()
	{
		for (int i = 1; i < body.size(); i++)
		{
			if (body[0][0] == body[i][0] && body[0][1] == body[i][1])
				return true;
		}
		if (body[0][0] <= mid_coords[0] - boundaries.active_field[0] / 2 || body[0][0] >= mid_coords[0] + boundaries.active_field[0] / 2 ||
			body[0][1] <= mid_coords[1] - boundaries.active_field[1] / 2 || body[0][1] >= mid_coords[1] + boundaries.active_field[1] / 2)
			return true;
		else
			return false;
	}

	void get_user_keyboard_input()
	{
		if (_kbhit())
			//because key arrows take two values, first 224, and then the id code itself
			for (int i = 0; i < 2; i++)
			{
				int key_code = _getch();
				switch (key_code)
				{
				case 72:
					//ARROW UP
					if (body[0][2] != 1)
						body[0][2] = 0;
					break;
				case 80:
					//ARROW DOWN
					if (body[0][2] != 0)
						body[0][2] = 1;
					break;
				case 75:
					//ARROW LEFT
					if (body[0][2] != 3)
						body[0][2] = 2;
					break;
				case 77:
					//ARROW RIGHT
					if (body[0][2] != 2)
						body[0][2] = 3;
					break;
				}
			}
	}

	void grow()
	{
		size++;

		body.push_back(tail_node);
	}
};


class Food
{
public:

	std::vector<int> pos, mid_coords = get_middle_xy();
	Field boudaries;
	void create(std::vector<std::vector<int>> player)
	{
		bool intersection_detected = true;
		while (intersection_detected)
		{
			intersection_detected = false;
			pos = { generate_random_number(mid_coords[0] - boudaries.active_field[0] / 2 + 1, 
											mid_coords[0] + boudaries.active_field[0] / 2 - 1),
					generate_random_number(mid_coords[1] - boudaries.active_field[1] / 2 + 1, 
											mid_coords[1] + boudaries.active_field[1] / 2 - 1) };

			for (int i = 0; i < player.size(); i++)
				if (player[i][0] == pos[0] && player[i][1] == pos[1])
					intersection_detected = true;
		}
		
	}

	void draw()
	{
		set_theme(NULL, get_current_theme_vector(get_all_theme_codes()), false, false);
		set_cursor_pos(pos[0], pos[1]);
		std::cout << "*";
		set_theme(NULL, get_current_theme_vector(get_all_theme_codes()), false, true);
	}

};


class Obsticles
{
//IDK, if you feel like creating levels, sure, but i don't wanna right now... it's just an empty class for now I guess
//why not just remove it? Ha, you funny... to guilttrip me for not doing it, duh
public:
	std::vector<std::vector<int>> coords;
	Field field;

private:
	
};


void play()
{
	Field arena;

	int score = 0;
	std::vector<WORD> theme = get_current_theme_vector(get_all_theme_codes());
	bool playing = true, eaten = false;

	pause("Press any key to start");

	Labels labels;
	Snake player;
	Food food;

	food.create(player.body);
	food.draw();
	while (playing)
	{
		playing = player.move();
		player.draw();
		eaten = player.eated(food.pos);
		labels.update_time();
		if (eaten)
		{
			eaten = false;
			labels.update_score(++score);
			food.create(player.body);
			food.draw();
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(75 / (labels.difficulty + 1)));
	}

	//END SCREEN
	set_theme(NULL, theme, false, false);
	std::string end_message = "Your score: " + std::to_string(score);
	centrilize_text(arena.mid_coords[0], arena.mid_coords[1] - 1, end_message.length(), 0, 0);
	std::cout << end_message << std::endl;
	pause("Press any key to go back");

	//SAVE GAME RESULTS
	if (score)
		append_to_players_file(score);
}
