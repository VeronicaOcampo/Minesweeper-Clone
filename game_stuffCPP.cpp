#include "game_stuff.h"

string format_name(const string& name) {
    if (name.empty()) return name;
    string formatted_name = name;
    formatted_name[0] = toupper(formatted_name[0]);
    for (int i = 1; i < formatted_name.size(); i++) {
        formatted_name[i] = tolower(formatted_name[i]);
    }
    return formatted_name;
}

void set_text(sf::Text &text, float x, float y) {
    sf::FloatRect text_rect = text.getLocalBounds();
    text.setOrigin(text_rect.left + text_rect.width / 2.0f, text_rect.top + text_rect.height / 2.0f);
    text.setPosition(sf::Vector2f(x, y));
}

void load_config(const string& filename, int& col_num, int& row_num, int& mine_num) {
    ifstream config_file(filename);
    if (config_file.is_open()) {
        config_file >> col_num >> row_num >> mine_num;
        config_file.close();
    } else {
        cerr << "Failed to open config file." << endl;
        exit(-1);
    }
}

void update_leaderboard_file(const string& player_name, int time) {
    ifstream leaderboard_file("files/leaderboard.txt");
    vector<pair<int, string>> leaderboard;
    string line;
    while (getline(leaderboard_file, line)) {
        size_t comma_pos = line.find(',');
        int score = stoi(line.substr(0, comma_pos));
        string name = line.substr(comma_pos + 1);
        leaderboard.emplace_back(score, name);
    }
    leaderboard_file.close();
    leaderboard.emplace_back(time, player_name);
    sort(leaderboard.begin(), leaderboard.end());

    if (leaderboard.size() > 5) {
        leaderboard.resize(5);
    }
    ofstream updated_leaderboard_file("files/leaderboard.txt");
    for (int i = 0; i < leaderboard.size(); i++) {
        updated_leaderboard_file << leaderboard[i].first << "," << leaderboard[i].second << "\n";
    }
    updated_leaderboard_file.close();
}

void save_leaderboard(const string& filename, const vector<pair<int, string>>& leaderboard) {
    ofstream file(filename);
    if (file.is_open()) {
        for (int i = 0; i < leaderboard.size(); i++) {
            file << leaderboard[i].first << "," << leaderboard[i].second << "\n";
        }
        file.close();
    } else {
        cerr << "Failed to open leaderboard." << endl;
    }
}
