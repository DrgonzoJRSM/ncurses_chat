#include "../include/name.h"
#include "../include/chat.h"

/**
 * @brief Проверка имени на пустоту
 * 
 * Не допускает ввод пользователем имени, состоящего только из пробелов
 *  
 * @return int 0 в случае успеха, -1 при ошибке 
 */
static int found_empty_or_spaces(char* name) {

    for (int i = 0; name[i] != '\0'; i++) {
    
        if (!isspace((unsigned char) name[i])) {
            return -1;
        }
    
    }

    return 0;
}

int send_name(struct message_history_t* history, struct windows_t* wins, int fd) {
    char name[MAX_NAME_LENGTH] = {0};
    char message[MESSAGE_SIZE] = {0};

    echo();
    mvwprintw(wins->input_win, 1, 1, "Enter your name: "); 
    wrefresh(wins->input_win);
    
    wgetnstr(wins->input_win, name, MAX_NAME_LENGTH - 1);
    noecho();

    werase(wins->input_win);
    box(wins->input_win, 0, 0);
    wrefresh(wins->input_win);

    if (found_empty_or_spaces(name) == 0 || strcmp(name, "!anonim") == 0) {
        snprintf(message, sizeof(message), "You joined as: <ANONIM>");
    
        strncpy(name, "ANONIM", MAX_NAME_LENGTH - 1);
    
        name[MAX_NAME_LENGTH - 1] = '\0';
    } else {
        snprintf(message, sizeof(message), "You joined as: %s", name);
    }

    ssize_t count_of_bytes = send(fd, name, strlen(name) + 1, 0);

    if (count_of_bytes <= 0) {
        perror("send_name: send");

        return -1;
    }

    add_message(history, wins->chat_height, message, CYAN);
    redraw_chat(history, wins->chat_win, wins->chat_height);

    return 0;
}
