#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;

string format_name(const string& name);
void set_text(sf::Text &text, float x, float y);
void load_config(const string& filename, int& col_num, int& row_num, int& mine_num);
void update_leaderboard_file(const string& player_name, int time);
void save_leaderboard(const string& filename, const vector<pair<int, string>>& leaderboard);
