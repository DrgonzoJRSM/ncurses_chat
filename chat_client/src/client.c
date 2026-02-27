#include "../include/common.h"
#include "../include/ui_init.h"
#include "../include/chat.h"
#include "../include/name.h"
#include "../include/recv_handler.h"
#include "../include/input_handler.h"
#include "../include/cleanup.h"

int main(int argc, char* argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip>\n", argv[0]);   

        return EXIT_FAILURE;
    } 

    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0) {
        perror("main: socket");

        return EXIT_FAILURE;
    } 

    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1],  &addr.sin_addr.s_addr) <= 0) {
        fprintf(stderr, "Incorrect address: %s\n", argv[1]);

        close(fd);

        return EXIT_FAILURE;
    }

    if (connect(fd, (struct sockaddr*) &addr, sizeof(addr)) < 0) {
        perror("main: connect");

        close(fd);

        return EXIT_FAILURE;
    }

    initscr();
    ncurses_settings();
    
    struct windows_t wins = {0};
    
    create_windows(&wins);

    struct message_history_t history = {
        .count = 0,
        .line_offset = 0,
    };

    pthread_mutex_init(&history.mutex, NULL);

    wattron(wins.status_win, COLOR_PAIR(CYAN));
    mvwprintw(wins.status_win, 0, 1, "Connected to server! Enter your name or '!anonim' to remain anonymous"); 
    wrefresh(wins.status_win);   
    
    if (send_name(&history, &wins, fd) < 0) {
        close(fd);

        endwin();

        return EXIT_FAILURE;
    }

    werase(wins.status_win);
    wrefresh(wins.status_win);
    mvwprintw(wins.status_win, 0, 1, "Type messages or '!quit' to exit or '!list' to get list of clients");
    wrefresh(wins.status_win);
    wattroff(wins.status_win, COLOR_PAIR(CYAN));

    atomic_int keep_working = 1;

    struct pthread_data_t* p_data = malloc(sizeof(struct pthread_data_t)); 

    if (!p_data) {
        perror("main: malloc");

        close(fd);

        endwin();

        return EXIT_FAILURE;
    }

    p_data->history = &history;
    p_data->keep_working = &keep_working;
    p_data->chat_height = wins.chat_height;
    p_data->fd = fd;

    pthread_t pthread = 0;

    if (pthread_create(&pthread, NULL, recv_handler, p_data) != 0) {
        perror("main: pthread_create");

        close(fd);

        free(p_data);

        endwin();

        return EXIT_FAILURE;
    }

    nodelay(wins.input_win, TRUE);

    int ch = 0;
    int pos = 0; 
    int last_message_count = 0;

    char buffer[MESSAGE_SIZE] = {0};

    while (atomic_load(&keep_working)) {

        if (last_message_count != history.count) {
            redraw_chat(&history, wins.chat_win, wins.chat_height);

            last_message_count = history.count;
        }

        ch = wgetch(wins.input_win);

        if (input_handler(&history, &wins, ch, &pos, fd, buffer) < 0) {
            break;
        }

    }

    cleanup(&history, &wins, &keep_working, pthread, fd);

    endwin();

    return EXIT_SUCCESS;
}


