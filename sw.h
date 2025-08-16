#pragma once
#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
#define CRT_SECURE_NO_WARNINGS
#include <experimental/filesystem>
#include <algorithm>
#include <Windows.h>
#include <iostream>
#include <fstream>
#include <conio.h>
#include <string>
#include <vector>
#include <chrono>
#include <atomic>
#include <thread>
#include <random>

//GENERAL SETTINGS
std::vector<WORD> empty_function(struct Themes* options[], std::vector<WORD> a, bool b, bool c);
void cursor_visibility(int option);

//POSITION
void centrilize_text(int central_x, int central_y, int text_size, int struct_size, int displacement);
void set_cursor_pos(int x, int y);
std::vector<int> get_middle_xy();

//KEYBOARD ACTIONS
void get_key_pressed_navigation(int* current_y, int* current_x, int min_y, int max_y, int min_x, int max_x, int change, bool* pressed_enter);

//THEMES
std::vector<WORD> set_theme(struct Themes* options[], std::vector<WORD> theme_vector, bool make_invisible, bool ordinary_fg);
std::vector<WORD> get_current_theme_vector(std::vector<WORD> all_themes);
void save_theme_externally(std::vector<WORD> theme_vector);
std::vector<WORD> get_all_theme_codes();
void save_current_theme(int theme);
int get_current_theme();
void pick_theme();

//SCOREBOARD
void sort_players(std::vector<std::string>* players_names, std::vector<int>* players_scores, std::vector<std::string>* registration_time, std::vector<int>* players_difficulties);
std::vector<std::string> read_from_player_file();
void append_to_players_file(int score);
void login(std::string player_name);

//DIFFICULTY
void change_current_difficulty(int difficulty);
void choose_difficulty_menu();
int get_current_difficulty();

//GAME
void play();