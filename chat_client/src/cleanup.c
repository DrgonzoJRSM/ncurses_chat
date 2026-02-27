#include "../include/cleanup.h"
#include "../include/chat.h"

void cleanup(struct message_history_t* history, struct windows_t* wins, atomic_int* keep_working, pthread_t pthread, int fd) {
    add_message(history, wins->chat_height, "Shutting down connection...", RED);
    redraw_chat(history, wins->chat_win, wins->chat_height);

    napms(2000);

    atomic_store(&keep_working, 0);

    pthread_join(pthread, NULL);

    pthread_mutex_destroy(&(history->mutex));

    shutdown(fd, SHUT_RDWR);
    close(fd);

    delwin(wins->chat_win);
    delwin(wins->status_win);
    delwin(wins->input_win);
}