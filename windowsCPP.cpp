#include <SFML/Graphics.hpp>
#include <iostream>
#include "windows.h"
#include "game_stuff.h"

GameWindow::GameWindow(int col_num, int row_num, int mine_num, const string& player_name)
    : col_num(col_num), row_num(row_num), mine_num(mine_num), flags_count(mine_num), game_over(false),
      debug_mode(false), paused(false), player_name(player_name),
      window(sf::VideoMode(col_num * 32, row_num * 32 + 100), "Minesweeper", sf::Style::Close) {
    load_resources();
    initial_game_grid();
    elapsed_time = sf::Time::Zero;
    total_paused_time = sf::Time::Zero;
}

void GameWindow::load_resources() {
    if (!texture_mine.loadFromFile("files/images/mine.png")){
        cerr << "Failed to load mine" << endl;
    }
    if (!texture_flag.loadFromFile("files/images/flag.png")){
        cerr << "Failed to load flag" << endl;
    }
    if (!texture_hidden.loadFromFile("files/images/tile_hidden.png")){
        cerr << "Failed to load tile_hidden" << endl;
    }
    if (!texture_revealed.loadFromFile("files/images/tile_revealed.png")){
        cerr << "Failed to load tile_revealed" << endl;
    }
    if (!texture_happy_face.loadFromFile("files/images/face_happy.png")){
        cerr << "Failed to load face_happy" << endl;
    }
    if (!texture_debug.loadFromFile("files/images/debug.png")){
        cerr << "Failed to load debug" << endl;
    }
    if (!texture_pause.loadFromFile("files/images/pause.png")){
        cerr << "Failed to load pause" << endl;
    }
    if (!texture_play.loadFromFile("files/images/play.png")){
        cerr << "Failed to load play" << endl;
    }
    if (!texture_leaderboard.loadFromFile("files/images/leaderboard.png")){
        cerr << "Failed to load leaderboard" << endl;
    }
    if (!texture_digits.loadFromFile("files/images/digits.png")){
        cerr << "Failed to load digits" << endl;
    }
    if (!texture_face_lose.loadFromFile("files/images/face_lose.png")){
        cerr << "Failed to load face_lose" << endl;
    }
    if (!texture_face_win.loadFromFile("files/images/face_win.png")){
        cerr << "Failed to load face_win" << endl;
    }
    if (!font.loadFromFile("files/font.ttf")){
        cerr << "Failed to load font" << endl;
    }

    for (int i = 1; i <= 8; i++) {
        sf::Texture texture;
        if (!texture.loadFromFile("files/images/number_" + to_string(i) + ".png")) {
            cerr << "Failed to load number texture " << i << endl;
            exit(-1);
        }
        textures_numbers.push_back(texture);
    }

    sprite_mine.setTexture(texture_mine);
    sprite_flag.setTexture(texture_flag);
    sprite_hidden.setTexture(texture_hidden);
    sprite_revealed.setTexture(texture_revealed);
    sprite_happy_face.setTexture(texture_happy_face);
    sprite_debug.setTexture(texture_debug);
    sprite_pause.setTexture(texture_pause);
    sprite_play.setTexture(texture_play);
    sprite_leaderboard.setTexture(texture_leaderboard);

    for (int i = 0; i < textures_numbers.size(); i++) {
        sf::Sprite sprite;
        sprite.setTexture(textures_numbers[i]);
        sprites_numbers.push_back(sprite);
    }

    counter_text.setFont(font);
    counter_text.setCharacterSize(24);
    counter_text.setFillColor(sf::Color::Red);

    timer_text.setFont(font);
    timer_text.setCharacterSize(24);
    timer_text.setFillColor(sf::Color::Red);
}

void GameWindow::initial_game_grid() {
    game_grid.assign(row_num, vector<int>(col_num, 0));
    revealed_tiles.assign(row_num, vector<bool>(col_num, false));
    flagged_tiles.assign(row_num, vector<bool>(col_num, false));
    srand(static_cast<unsigned int>(time(nullptr)));
    int mines_placed = 0;
    while (mines_placed < mine_num) {
        int x = rand() % col_num;
        int y = rand() % row_num;
        if (game_grid[y][x] == -1) {
            continue;
        }
        game_grid[y][x] = -1;
        mines_placed++;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int nx = x + i;
                int ny = y + j;
                if (nx >= 0 && nx < col_num && ny >= 0 && ny < row_num && game_grid[ny][nx] != -1) {
                    game_grid[ny][nx]++;
                }
            }
        }
    }
}

void GameWindow::reset_game() {
    initial_game_grid();
    revealed_tiles.assign(row_num, vector<bool>(col_num, false));
    flagged_tiles.assign(row_num, vector<bool>(col_num, false));
    game_over = false;
    flags_count = mine_num;
    sprite_happy_face.setTexture(texture_happy_face);
    game_clock.restart();
    elapsed_time = sf::Time::Zero;
    total_paused_time = sf::Time::Zero;
}

void GameWindow::render() {
    window.clear(sf::Color(192, 192, 192));
    if(paused) {
        for (int y = 0; y < row_num; y++) {
            for (int x = 0; x < col_num; x++) {
                sprite_hidden.setPosition(x*32, y*32);
                window.draw(sprite_hidden);
            }
        }
    }
    else{
        for (int y = 0; y < row_num; y++) {
            for (int x = 0; x < col_num; x++) {
                sf::Sprite sprite;
                if(revealed_tiles[y][x]) {
                  sprite = sprite_revealed;
                }
                else {
                    sprite = sprite_hidden;
                }
                sprite.setPosition(x * 32, y * 32);
                window.draw(sprite);
                if (revealed_tiles[y][x]) {
                    if (game_grid[y][x] == -1) {
                        sprite_mine.setPosition(x * 32, y * 32);
                        window.draw(sprite_mine);
                    } else if (game_grid[y][x] > 0) {
                        sprites_numbers[game_grid[y][x] - 1].setPosition(x * 32, y * 32);
                        window.draw(sprites_numbers[game_grid[y][x] - 1]);
                    }
                } else if (flagged_tiles[y][x]) {
                    sprite_flag.setPosition(x * 32, y * 32);
                    window.draw(sprite_flag);
                }
            }

        }
    }
    sprite_happy_face.setPosition(window.getSize().x / 2 - 16, row_num * 32);
    window.draw(sprite_happy_face);

    sprite_debug.setPosition(window.getSize().x - 304, row_num * 32);
    window.draw(sprite_debug);

    sprite_pause.setPosition(window.getSize().x - 240, row_num * 32);
    sprite_play.setPosition(window.getSize().x - 240, row_num * 32);
    if(paused) {
        window.draw(sprite_play);
    }
    else {
        window.draw(sprite_pause);
    }

    sprite_leaderboard.setPosition(window.getSize().x - 176, row_num * 32);
    window.draw(sprite_leaderboard);
    update_counter();
    update_timer();
    window.draw(counter_text);
    window.draw(timer_text);

    window.display();
}

void GameWindow::update_counter() {
    int abs_flags_count = abs(flags_count);
    int digit1 = abs_flags_count / 100;
    int digit2 = (abs_flags_count / 10) % 10;
    int digit3 = abs_flags_count % 10;

    sf::IntRect digit_rect(0, 0, 21, 32);
    digit_rect.left = digit1 * 21;
    sf::Sprite digit_sprite1(texture_digits, digit_rect);
    digit_sprite1.setPosition(21, row_num * 32 + 16);
    window.draw(digit_sprite1);

    digit_rect.left = digit2 * 21;
    sf::Sprite digit_sprite2(texture_digits, digit_rect);
    digit_sprite2.setPosition(42, row_num * 32 + 16);
    window.draw(digit_sprite2);

    digit_rect.left = digit3 * 21;
    sf::Sprite digit_sprite3(texture_digits, digit_rect);
    digit_sprite3.setPosition(63, row_num * 32 + 16);
    window.draw(digit_sprite3);
}

void GameWindow::update_timer() {
    if (!paused) {
        sf::Time current_time = game_clock.getElapsedTime();
        elapsed_time = current_time - total_paused_time;
    }

    int total_seconds = static_cast<int>(elapsed_time.asSeconds());
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;

    sf::IntRect digit_rect(0, 0, 21, 32);
    digit_rect.left = (minutes / 10 % 10) * 21;
    sf::Sprite minute_digit1(texture_digits, digit_rect);
    minute_digit1.setPosition(window.getSize().x - 97, row_num * 32 + 16);
    window.draw(minute_digit1);

    digit_rect.left = (minutes % 10) * 21;
    sf::Sprite minute_digit2(texture_digits, digit_rect);
    minute_digit2.setPosition(window.getSize().x - 76, row_num * 32 + 16);
    window.draw(minute_digit2);

    digit_rect.left = (seconds / 10 % 10) * 21;
    sf::Sprite second_digit1(texture_digits, digit_rect);
    second_digit1.setPosition(window.getSize().x - 54, row_num * 32 + 16);
    window.draw(second_digit1);

    digit_rect.left = (seconds % 10) * 21;
    sf::Sprite second_digit2(texture_digits, digit_rect);
    second_digit2.setPosition(window.getSize().x - 33, row_num * 32 + 16);
    window.draw(second_digit2);
}

void GameWindow::process_event() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::MouseButtonPressed) {
            int x = event.mouseButton.x / 32;
            int y = event.mouseButton.y / 32;

            if (event.mouseButton.button == sf::Mouse::Left) {
                if (y >= row_num) {
                    if (x >= (col_num / 2 - 1) && x <= (col_num / 2)) {
                        reset_game();
                    } else if (x == col_num - 9) {
                        debug_mode = !debug_mode;
                        if (debug_mode) {
                            for (int i = 0; i < row_num; i++) {
                                for (int j = 0; j < col_num; j++) {
                                    if (game_grid[i][j] == -1 && !revealed_tiles[i][j]) {
                                        revealed_tiles[i][j] = true;
                                    }
                                }
                            }
                        } else {
                            for (int i = 0; i < row_num; i++) {
                                for (int j = 0; j < col_num; j++) {
                                    if (game_grid[i][j] == -1 && revealed_tiles[i][j] && !flagged_tiles[i][j]) {
                                        revealed_tiles[i][j] = false;
                                    }
                                }
                            }
                        }
                    } else if (x == col_num - 7) {
                        paused = !paused;
                        if (paused) {
                            pause_time = game_clock.getElapsedTime();
                        } else {
                            total_paused_time += game_clock.getElapsedTime() - pause_time;
                        }
                    } else if (x == col_num - 5) {
                        show_leaderboard();
                    }
                } else {
                    reveal_tile(x, y);
                }
            } else if (event.mouseButton.button == sf::Mouse::Right) {
                if (y < row_num) {
                    toggle_flag(x, y);
                }
            }
        }
    }
}

void GameWindow::reveal_tile(int x, int y) {
    if (x < 0 || x >= col_num || y < 0 || y >= row_num || revealed_tiles[y][x] || flagged_tiles[y][x]) {
        return;
    }
    revealed_tiles[y][x] = true;
    if (game_grid[y][x] == -1) {
        game_over = true;
        for (int i = 0; i < row_num; i++) {
            for (int j = 0; j < col_num; j++) {
                if (game_grid[i][j] == -1) {
                    revealed_tiles[i][j] = true;
                }
            }
        }
        sprite_happy_face.setTexture(texture_face_lose);
    } else if (game_grid[y][x] == 0) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                reveal_tile(x + i, y + j);
            }
        }
    }
    check_victory();
}

void GameWindow::toggle_flag(int x, int y) {
    if (x < 0 || x >= col_num || y < 0 || y >= row_num || revealed_tiles[y][x]) return;
    flagged_tiles[y][x] = !flagged_tiles[y][x];
    if (flagged_tiles[y][x]) {
        flags_count--;
    } else {
        flags_count++;
    }
}

void GameWindow::check_victory() {
    int revealed_count = 0;
    for (int y = 0; y < row_num; y++) {
        for (int x = 0; x < col_num; x++) {
            if (revealed_tiles[y][x]) {
                revealed_count++;
            }
        }
    }
    if (revealed_count == col_num * row_num - mine_num) {
        game_over = true;
        sprite_happy_face.setTexture(texture_face_win);
        update_leaderboard();
    }
}

void GameWindow::show_leaderboard() {
    paused = true;
    pause_time = game_clock.getElapsedTime();
    LeaderboardWindow leaderboard_window(window.getSize().x, window.getSize().y, player_name, static_cast<int>(elapsed_time.asSeconds()));
    leaderboard_window.run();
    total_paused_time += game_clock.getElapsedTime() - pause_time;
    paused = false;
}

void GameWindow::update_leaderboard() {
    int duration = static_cast<int>(elapsed_time.asSeconds());
    update_leaderboard_file(player_name, duration);
}

void GameWindow::run() {
    game_clock.restart();
    while (window.isOpen()) {
        process_event();
        render();
    }
}

WelcomeWindow::WelcomeWindow(int window_width, int window_height)
    : window(sf::VideoMode(window_width, window_height), "Welcome to Minesweeper", sf::Style::Close), is_name_entered(false) {
    if (!font.loadFromFile("files/font.ttf")) {
        cerr << "Failed to load font!" << endl;
        exit(-1);
    }

    welcome_text.setFont(font);
    welcome_text.setString("WELCOME TO MINESWEEPER!");
    welcome_text.setCharacterSize(24);
    welcome_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    welcome_text.setFillColor(sf::Color::White);
    set_text(welcome_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 150);

    enter_name_txt.setFont(font);
    enter_name_txt.setString("Enter your name:");
    enter_name_txt.setCharacterSize(20);
    enter_name_txt.setFillColor(sf::Color::White);
    set_text(enter_name_txt, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 75);

    name_text.setFont(font);
    name_text.setCharacterSize(18);
    name_text.setFillColor(sf::Color::Yellow);
    name_text.setString("|");
    set_text(name_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 45);
}

void WelcomeWindow::run() {
    while (window.isOpen()) {
        process_event();
        render();
    }
}

void WelcomeWindow::process_event() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::TextEntered) {
            text_inputted(event.text.unicode);
        } else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Enter) {
                enter();
            } else if (event.key.code == sf::Keyboard::Backspace) {
                backspace();
            }
        }
    }
}

void WelcomeWindow::render() {
    window.clear(sf::Color::Blue);
    window.draw(welcome_text);
    window.draw(enter_name_txt);
    window.draw(name_text);
    window.display();
}

void WelcomeWindow::text_inputted(sf::Uint32 unicode) {
    if (isalpha(unicode) && player_name.size() < 10) {
        player_name += static_cast<char>(unicode);
        player_name = format_name(player_name);
    }
    name_text.setString(player_name + '|');
    set_text(name_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 45);
}

void WelcomeWindow::backspace() {
    if (!player_name.empty()) {
        player_name.pop_back();
        name_text.setString(player_name + '|');
        set_text(name_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 45);
    }
}

void WelcomeWindow::enter() {
    if (!player_name.empty()) {
        is_name_entered = true;
        window.close();
    }
}

string WelcomeWindow::get_player_name() const {
    if (is_name_entered) {
        return player_name;
    } else {
        return "";
    }
}

LeaderboardWindow::LeaderboardWindow(int window_width, int window_height, const string& player_name, int player_time)
    : window(sf::VideoMode(window_width, window_height), "Leaderboard", sf::Style::Close), current_player(player_name), current_player_time(player_time), is_current_player(false) {
    if (!font.loadFromFile("files/font.ttf")) {
        cerr << "Failed to load font!" << endl;
        exit(-1);
    }

    title_text.setFont(font);
    title_text.setString("LEADERBOARD");
    title_text.setCharacterSize(20);
    title_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    title_text.setFillColor(sf::Color::White);
    set_text(title_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 150);
    content_text.setFont(font);
    content_text.setCharacterSize(18);
    content_text.setFillColor(sf::Color::White);

    load_leaderboard();
}

void LeaderboardWindow::load_leaderboard() {
    ifstream file("files/leaderboard.txt");
    if (!file.is_open()) {
        cerr << "Failed to open leaderboard file!" << endl;
        return;
    }

    leaderboard_entries.clear();
    string line;
    while (getline(file, line)) {
        size_t comma_pos = line.find(',');
        if (comma_pos != string::npos) {
            int time = convert_time_str_to_seconds(line.substr(0, comma_pos));
            string name = line.substr(comma_pos + 1);
            leaderboard_entries.emplace_back(time, name);
        }
    }
    file.close();

    if (current_player_time >= 0) {
        bool player_found = false;
        for (int i = 0; i < leaderboard_entries.size(); i++) {
            if (leaderboard_entries[i].second == current_player) {
                leaderboard_entries[i].first = current_player_time;
                player_found = true;
                break;
            }
        }
        if (!player_found) {
            leaderboard_entries.emplace_back(current_player_time, current_player);
        }
    }

    sort(leaderboard_entries.begin(), leaderboard_entries.end(), [](const pair<int, string>& a, const pair<int, string>& b) {
        return a.first < b.first;
    });

    if (leaderboard_entries.size() > 5) {
        leaderboard_entries.resize(5);
    }

    string leaderboard_text;
    for (int i = 0; i < leaderboard_entries.size(); i++) {
        leaderboard_text += to_string(i + 1) + ". ";
        int minutes = leaderboard_entries[i].first / 60;
        int seconds = leaderboard_entries[i].first % 60;
        if (minutes < 10) {
            leaderboard_text += "0";
        }
        leaderboard_text += to_string(minutes) + ":";
        if (seconds < 10) {
            leaderboard_text += "0";
        }
        leaderboard_text += to_string(seconds) + " " + leaderboard_entries[i].second;
        if (leaderboard_entries[i].second == current_player && leaderboard_entries[i].first == current_player_time) {
            leaderboard_text += " *";
            is_current_player = true;
        }
        leaderboard_text += "\n";
    }
    content_text.setString(leaderboard_text);
    set_text(content_text, window.getSize().x / 2.0f, window.getSize().y / 2.0f - 75);
}

void LeaderboardWindow::render() {
    window.clear(sf::Color::Blue);
    window.draw(title_text);
    window.draw(content_text);
    window.display();
}

void LeaderboardWindow::process_event() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
    }
}

void LeaderboardWindow::run() {
    while (window.isOpen()) {
        process_event();
        render();
    }
}

string LeaderboardWindow::format_time(int total_seconds) {
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;
    string formatted_time;
    if (minutes < 10) {
        formatted_time += "0";
    }
    formatted_time += to_string(minutes) + ":";
    if (seconds < 10) {
        formatted_time += "0";
    }
    formatted_time += to_string(seconds);
    return formatted_time;
}

int LeaderboardWindow::convert_time_str_to_seconds(const string& time_str) {
    int minutes = stoi(time_str.substr(0, 2));
    int seconds = stoi(time_str.substr(3, 2));
    return minutes * 60 + seconds;
}
