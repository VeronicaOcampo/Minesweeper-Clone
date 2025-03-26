#include <SFML/Graphics.hpp>
#include "windows.h"
#include "game_stuff.h"

int main() {
    int col_num, row_num, mine_num;
    load_config("files/config.cfg", col_num, row_num, mine_num);

    if (col_num < 22) {
        col_num = 22;
    }
    if (row_num < 16) {
        row_num = 16;
    }

    const int window_width = col_num * 32;
    const int window_height = (row_num * 32) + 100;

    WelcomeWindow welcome_window(window_width, window_height);
    welcome_window.run();

    if (!welcome_window.get_player_name().empty()) {
        GameWindow game_window(col_num, row_num, mine_num, welcome_window.get_player_name());
        game_window.run();
        game_window.show_leaderboard();
    }

    return 0;
}
