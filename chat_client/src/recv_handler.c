#include "../include/recv_handler.h"
#include "../include/chat.h"

void* recv_handler(void* arg) {
    struct pthread_data_t* p_data = (struct pthread_data_t*) arg;

    struct message_history_t* history = p_data->history;
    
    atomic_int* keep_working = p_data->keep_working;

    int chat_height = p_data->chat_height;
    int fd = p_data->fd;

    free(p_data);

    char message[MESSAGE_SIZE] = {0};

    ssize_t count_of_bytes = 0;

    while (atomic_load(&keep_working)) {
        memset(message, 0, MESSAGE_SIZE);

        count_of_bytes = recv(fd, message, MESSAGE_SIZE - 1, 0);

        if (count_of_bytes <= 0) {

            if (count_of_bytes == 0) {
                add_message(history, chat_height, "Server disonnected!", RED);
            } else {
                perror("recv_handle: recv");
            }

            atomic_store(keep_working, 0);

            break;
        }

        add_message(history, chat_height, message, YELLOW);
    }

    return NULL;
}