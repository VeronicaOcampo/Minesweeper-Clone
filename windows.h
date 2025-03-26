#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class WelcomeWindow {
private:
    void process_event();
    void render();
    void text_inputted(sf::Uint32 unicode);
    void backspace();
    void enter();

    sf::RenderWindow window;
    sf::Font font;
    sf::Text welcome_text;
    sf::Text enter_name_txt;
    sf::Text name_text;
    string player_name;
    bool is_name_entered;

public:
    WelcomeWindow(int window_width, int window_height);
    void run();
    string get_player_name() const;
};

class GameWindow {
private:
    int col_num;
    int row_num;
    int mine_num;
    int flags_count;
    bool game_over;
    bool debug_mode;
    bool paused;
    string player_name;

    sf::RenderWindow window;
    vector<vector<int>> game_grid; // -1 for mine & 0-8 for numbers
    vector<vector<bool>> revealed_tiles;
    vector<vector<bool>> flagged_tiles;
    sf::Texture texture_mine;
    sf::Texture texture_flag;
    sf::Texture texture_hidden;
    sf::Texture texture_revealed;
    vector<sf::Texture> textures_numbers;
    sf::Texture texture_happy_face;
    sf::Texture texture_debug;
    sf::Texture texture_pause;
    sf::Texture texture_play;
    sf::Texture texture_leaderboard;
    sf::Texture texture_digits;
    sf::Texture texture_face_lose;
    sf::Texture texture_face_win;
    sf::Font font;

    sf::Sprite sprite_mine;
    sf::Sprite sprite_flag;
    sf::Sprite sprite_hidden;
    sf::Sprite sprite_revealed;
    vector<sf::Sprite> sprites_numbers;
    sf::Sprite sprite_happy_face;
    sf::Sprite sprite_debug;
    sf::Sprite sprite_pause;
    sf::Sprite sprite_play;
    sf::Sprite sprite_leaderboard;
    sf::Text counter_text;
    sf::Text timer_text;

    sf::Clock game_clock;
    sf::Time elapsed_time;
    sf::Time pause_time;
    sf::Time total_paused_time;

    void load_resources();
    void initial_game_grid();
    void reset_game();
    void render();
    void process_event();
    void reveal_tile(int x, int y);
    void toggle_flag(int x, int y);
    void check_victory();
    void update_leaderboard();
    void update_timer();
    void update_counter();

public:
    GameWindow(int col_num, int row_num, int mine_num, const string& player_name);
    void run();
    void show_leaderboard();
};

class LeaderboardWindow {
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text title_text;
    sf::Text content_text;
    vector<pair<int, string>> leaderboard_entries;
    string current_player;
    int current_player_time;
    bool is_current_player;

    void load_leaderboard();
    void render();
    void process_event();

public:
    LeaderboardWindow(int window_width, int window_height, const string& player_name, int player_time);
    void run();
    int convert_time_str_to_seconds(const string& time_str);
    string format_time(int total_seconds);
};

string format_name(const string& name);
void set_text(sf::Text &text, float x, float y);
void load_config(const string& filename, int& col_num, int& row_num, int& mine_num);
void update_leaderboard_file(const string& player_name, int time);
void save_leaderboard(const string& filename, const vector<pair<int, string>>& leaderboard);
