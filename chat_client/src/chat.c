#include "../include/chat.h"

static int calculate_line_count(int max_x, const char* message) {
    max_x -=15;
    return (strlen(message) + max_x - 1) / max_x + 1;
}

void add_message(struct message_history_t* history, int chat_height, char* message, enum colors color) {
    pthread_mutex_lock(&(history->mutex));

    int line_count = calculate_line_count(104, message);

    if (history->count < MAX_MESSAGES_COUNT) {
        strncpy(history->messages[history->count].message, message, MESSAGE_SIZE - 1);

        history->messages[history->count].message[MESSAGE_SIZE - 1] = '\0';
        history->messages[history->count].color = color;
        history->messages[history->count].line_count = line_count;
        history->count++;
    } else {

        for (int i = 1; i < MAX_MESSAGES_COUNT; i++) {
            strcpy(history->messages[i - 1].message, history->messages[i].message);

            history->messages[i - 1].color = history->messages[i].color;
            history->messages[i - 1].line_count = history->messages[i].line_count;
        }

        strncpy(history->messages[MAX_MESSAGES_COUNT - 1].message, message, MESSAGE_SIZE - 1);

        history->messages[MAX_MESSAGES_COUNT - 1].message[MESSAGE_SIZE - 1] = '\0';
        history->messages[MAX_MESSAGES_COUNT - 1].color = color;
        history->messages[MAX_MESSAGES_COUNT - 1].line_count = line_count;
    }

    int total_lines = 0;
    
    for (int i = 0; i < history->count; i++) {
        total_lines += history->messages[i].line_count;
    }
    
    if (total_lines > chat_height) {
        history->line_offset = total_lines - chat_height;
    } else {
        history->line_offset = 0;
    }

    pthread_mutex_unlock(&(history->mutex));
}

/**
 * @brief Вывод сообщения с добавлением временной метки
 */
static void mvwprintw_with_time_prefix(WINDOW* chat_win, int y_coord, int x_coord, char* message, enum colors color) {
    time_t mytime = time(NULL);
    struct tm *now = localtime(&mytime);

    wattron(chat_win, COLOR_PAIR(color));
    mvwprintw(chat_win, y_coord, x_coord, "[%02d:%02d:%02d]    %s", now->tm_hour, now->tm_min, now->tm_sec, message);
    wattroff(chat_win, COLOR_PAIR(color));
}

void redraw_chat(struct message_history_t* history, WINDOW* chat_win, int chat_height) {
    pthread_mutex_lock(&(history->mutex));

    werase(chat_win);
    
    int current_line = 1;
    int lines_printed = 0;
    int lines_to_skip = history->line_offset;

    for (int i = 0; i < history->count && lines_printed < chat_height; i++) {
       
        if (lines_to_skip > 0) {
            if (lines_to_skip >= history->messages[i].line_count) {
                lines_to_skip -= history->messages[i].line_count;
                continue;
            } else {
                lines_to_skip = 0;
            }
        }
        
        mvwprintw_with_time_prefix(chat_win, current_line, 1, 
                                   history->messages[i].message, 
                                   history->messages[i].color);
        
        int last_line = getcury(chat_win);
        int actual_lines = last_line - current_line + 1;
        
        lines_printed += actual_lines;
        current_line = last_line + 1;
    }

    box(chat_win, 0, 0);
    wrefresh(chat_win);

    pthread_mutex_unlock(&(history->mutex));
}