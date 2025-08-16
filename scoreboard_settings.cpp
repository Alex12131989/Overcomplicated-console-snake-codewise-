#include "sw.h"

std::vector<std::string> read_from_player_file()
{
	std::vector<std::string> players;
	std::string player_info;


	std::experimental::filesystem::path current_path = std::experimental::filesystem::current_path();
	current_path /= "Players";
	std::experimental::filesystem::create_directories(current_path);

	current_path /= "history.txt";
	std::ofstream create_player_file(current_path, std::ios::app);
	create_player_file.close();

	std::ifstream player_file(current_path, std::ios::in);

	while (std::getline(player_file, player_info))
	{
		players.push_back(player_info);
	}
	player_file.close();

	return players;
}

std::string get_current_time()
{
	std::string ct;
	std::chrono::zoned_time full_current_time{ "America/New_York", std::chrono::system_clock::now() };
	auto current_time = full_current_time.get_local_time();
	auto floored = std::chrono::floor<std::chrono::days>(current_time);
	std::chrono::year_month_day ymd = std::chrono::year_month_day{ floored };
	std::chrono::hh_mm_ss hms = std::chrono::hh_mm_ss{ current_time - floored };
	int year = int(ymd.year()), 
		month = unsigned(ymd.month()), 
		day = unsigned(ymd.day()), 
		hour = hms.hours().count(), 
		min = hms.minutes().count(), 
		sec = hms.seconds().count();

	ct = std::to_string(month) + "/" + std::to_string(day) + "/" + std::to_string(year) + "|" + std::to_string(hour) + "." + 
		std::to_string(min) + "." + std::to_string(sec);

	return ct;
}

void append_to_players_file(int score)
{
	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Players";
	std::experimental::filesystem::path working_path2 = working_path;
	working_path /= "history.txt";
	working_path2 /= "current_player.txt";
	std::ofstream player_file(working_path, std::ios::app);
	std::ifstream current_player_file(working_path2);
	std::string current_player;

	std::string time = get_current_time();

	std::getline(current_player_file, current_player);
	current_player_file.close();

	int pos = current_player.find(" ", 0);
	std::string new_player_name = current_player.substr(0, pos);
	int difficulty = std::stoi(current_player.substr(pos + 1));

	if (new_player_name.size() != 0)
		player_file << new_player_name << " " << score << " " << time << " " << difficulty << std::endl;
	player_file.close();
}

void login(std::string player_name)
{
	std::transform(player_name.begin(), player_name.end(), player_name.begin(), ::toupper);

	std::experimental::filesystem::path working_path = std::experimental::filesystem::current_path();
	working_path /= "Players";
	std::experimental::filesystem::create_directories(working_path);

	working_path /= "current_player.txt";
	std::ofstream current_player_file(working_path);
	//default is normal
	int difficulty = 1;
	current_player_file << player_name << " " << difficulty;

	current_player_file.close();

}

std::vector<int> quicksort(std::vector<int> scores, bool increasing)
{
	if (scores.size() <= 1)
		return scores;

	int pivot = scores[scores.size() - 1], j = -1; 
	for (int i = 0; i < scores.size() - 1; i++)
		if (increasing)
		{
			if (scores[i] < pivot)
			{
				j++;
				std::swap(scores[j], scores[i]);
			}
		}
		else
			if (scores[i] > pivot)
			{
				j++;
				std::swap(scores[j], scores[i]);
			}

	std::swap(scores[j + 1], scores[scores.size() - 1]);

	std::vector<int> left(scores.begin(), scores.begin() + (j + 1));
	std::vector<int> right(scores.begin() + (j + 2), scores.end());

	left = quicksort(left, increasing);
	right = quicksort(right, increasing);

	left.push_back(pivot);
	left.insert(left.end(), right.begin(), right.end());
	return left;
}

template <typename T, typename T2, typename T3, typename T4>
void swap_players_info(std::vector<T>* info1,  std::vector<T2>* info2, std::vector<T3>* info3, 
	std::vector<T4>* unsorted, std::vector<T4>* sorted, int start, int end)
{
	bool found = false;
	for (int i = 0; i < start; i++)
	{
		info1->insert(info1->end(), (*info1)[0]);
		info1->erase(info1->begin());

		info2->insert(info2->end(), (*info2)[0]);
		info2->erase(info2->begin());

		info3->insert(info3->end(), (*info3)[0]);
		info3->erase(info3->begin());
	}

	for (int i = 0; i < end - start; i++)
	{
		for (int j = 0; !found; j++)
			if ((*sorted)[i] == (*unsorted)[j])
			{
				found = true;
				unsorted->insert(unsorted->end(), 0);
				unsorted->erase(unsorted->begin() + j);

				info1->insert(info1->end(), (*info1)[j]);
				info1->erase(info1->begin() + j);

				info2->insert(info2->end(), (*info2)[j]);
				info2->erase(info2->begin() + j);

				info3->insert(info3->end(), (*info3)[j]);
				info3->erase(info3->begin() + j);
			}
		found = false;
	}
	for (int i = 0; i < info1->size() - end; i++)
	{
		info1->insert(info1->end(), (*info1)[0]);
		info1->erase(info1->begin());

		info2->insert(info2->end(), (*info2)[0]);
		info2->erase(info2->begin());

		info3->insert(info3->end(), (*info3)[0]);
		info3->erase(info3->begin());
	}

}

std::vector<int> find_matches(int i, std::vector<int> vector, int size)
{
	bool match_found = false;
	std::vector<int> indeces;
	for (int j = i + 1; j < size; j++)
		{
			if (vector[i] == vector[j] && vector[i] != -100)
			{
				match_found = true;
				indeces.push_back(j);
				vector[j] = -100;
			}
	}
	if (match_found)
	{
		indeces.push_back(i);
		match_found = false;
	std::rotate(indeces.rbegin(), indeces.rbegin() + 1, indeces.rend());
	}
	return indeces;
}

std::vector<std::vector<int>> get_registration_times(std::vector<std::string> registration_time)
{
	std::vector<std::vector<int>> registration_times = { {/*months*/}, {/*days*/}, {/*years*/}, {/*hours*/}, {/*minutes*/}, {/*seconds*/} };
	std::vector<int> positions;
	for (int j = 0; j < registration_time.size(); j++)
	{
		positions.push_back(registration_time[j].find("/", 0));
		registration_times[0].push_back(std::stoi(registration_time[j].substr(0, positions[0])));

		positions.push_back(registration_time[j].find("/", positions[0] + 1));
		registration_times[1].push_back(std::stoi(registration_time[j].substr(positions[0] + 1, positions[0] - positions[1] - 1)));

		positions.push_back(registration_time[j].find("|", positions[1] + 1));
		registration_times[2].push_back(std::stoi(registration_time[j].substr(positions[1] + 1, positions[1] - positions[2] - 1)));

		positions.push_back(registration_time[j].find(".", positions[2] + 1));
		registration_times[3].push_back(std::stoi(registration_time[j].substr(positions[2] + 1, positions[2] - positions[3] - 1)));

		positions.push_back(registration_time[j].find(".", positions[3] + 1));
		registration_times[4].push_back(std::stoi(registration_time[j].substr(positions[3] + 1, positions[3] - positions[4] - 1)));

		registration_times[5].push_back(std::stoi(registration_time[j].substr(positions[4] + 1)));

		positions.clear();
	}

	return registration_times;
}

void find_sort_repetitions(std::vector<std::string>* players_names, std::vector<int>* players_scores, std::vector<std::string>* registration_time, 
	std::vector<int>* players_difficulties, std::vector<int> matched_indeces, std::vector<int> matched_values, int size, int time_to_sort)
{
	for (int i = 0, flag_index = 0, times_traversed = 0; i < size - 1; i++)
	{
		if (matched_indeces[i + 1] == -100)
		{
			if (time_to_sort < 6)
			{
				std::vector<std::vector<int>> registration_times = { {/*months*/}, {/*days*/}, {/*years*/}, {/*hours*/}, {/*minutes*/}, {/*seconds*/} },
					registration_times2 = registration_times;
				registration_times[time_to_sort] = matched_values;

				for (int j = flag_index; j <= matched_indeces[i]; j++)
					registration_times2[time_to_sort].push_back(registration_times[time_to_sort][j]);

				registration_times[time_to_sort] = quicksort(registration_times2[time_to_sort], true);
				swap_players_info(players_names, registration_time, players_difficulties, &registration_times2[time_to_sort], &registration_times[time_to_sort],
					flag_index, matched_indeces[i] + 1);
			}
			else
			{
				std::vector<int> sorted_difficulties, difficulties;

				for (int j = flag_index; j <= matched_indeces[i]; j++)
					difficulties.push_back(matched_values[j]);

				sorted_difficulties = quicksort(difficulties, false);

				swap_players_info(players_names, registration_time, players_difficulties, &difficulties, &sorted_difficulties, flag_index, matched_indeces[i] + 1);
			}
		}
		if (i != 0)
			if (matched_indeces[i] == -100 && matched_indeces.begin() + i != matched_indeces.end())
				flag_index = matched_indeces[i + 1];
	}
}

void sort_players(std::vector<std::string>* players_names, std::vector<int>* players_scores, std::vector<std::string>* registration_time, 
	std::vector<int>* players_difficulties)
{
	std::vector<int> initial_score_positions = *players_scores;
	std::vector<int> matches, check_history, all_matches;
	std::vector<std::vector<int>> registration_times = get_registration_times(*registration_time);

	//SORT ALL THE RECEIVED VECTORS
	*players_scores = quicksort(*players_scores, false);
	swap_players_info(players_names, registration_time, players_difficulties, &initial_score_positions, players_scores, 0, players_names->size());


	for (int i = 0; i < players_scores->size(); i++)
	{
		if (std::find(check_history.begin(), check_history.end(), i) == check_history.end())
		{
			matches = find_matches(i, *players_scores, players_scores->size());

			if (matches.size() == 0)
				matches.push_back(i);
			else
			{
				all_matches.insert(all_matches.end(), matches.begin(), matches.end());
				all_matches.push_back(-100);
			}

			check_history.insert(check_history.end(), matches.begin(), matches.end());
			matches.clear();
		}
	}


	if (all_matches.size())
	{
		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[5], all_matches.size(), 5);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[4], all_matches.size(), 4);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[3], all_matches.size(), 3);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[1], all_matches.size(), 1);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[0], all_matches.size(), 0);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, registration_times[2], all_matches.size(), 2);
		registration_times = get_registration_times(*registration_time);

		find_sort_repetitions(players_names, players_scores, registration_time, players_difficulties, all_matches, *players_difficulties, all_matches.size(), 6);
	}
}
