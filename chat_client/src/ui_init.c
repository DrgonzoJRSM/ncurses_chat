#include "../include/ui_init.h"

void ncurses_settings(void) {
    cbreak();  
    noecho();
    keypad(stdscr, TRUE);
    curs_set(1);

    start_color();

    init_pair(GREEN, COLOR_GREEN, COLOR_BLACK);
    init_pair(YELLOW, COLOR_YELLOW, COLOR_BLACK);
    init_pair(RED, COLOR_RED, COLOR_BLACK);
    init_pair(CYAN, COLOR_CYAN, COLOR_BLACK);

    refresh();
}

void create_windows(struct windows_t* wins) {
    int max_y = 0;
    int max_x = 0;

    getmaxyx(stdscr, max_y, max_x);

    wins->chat_height = max_y - INPUT_WIN_HEIGHT - STATUS_WIN_HEIGHT;
    wins->chat_width = max_x;

    wins->chat_win = newwin(wins->chat_height, wins->chat_width, 0, 0);
    wins->status_win = newwin(STATUS_WIN_HEIGHT, wins->chat_width, wins->chat_height, 0);
    wins->input_win = newwin(INPUT_WIN_HEIGHT, wins->chat_width, wins->chat_height + STATUS_WIN_HEIGHT, 0);

    box(wins->input_win, 0, 0);
    box(wins->chat_win, 0, 0);

    scrollok(wins->chat_win, TRUE);

    keypad(wins->input_win, TRUE);

    wrefresh(wins->chat_win);
    wrefresh(wins->status_win);
    wrefresh(wins->input_win);

    refresh();
}
