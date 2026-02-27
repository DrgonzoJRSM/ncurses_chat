#include "../include/input_handler.h"
#include "../include/chat.h"

/**
 * @brief Обработчик нажатия KEY_UP
 * 
 * Прокручивает сообщения вверх
 * 
 */
static void KEY_UP_handler(struct message_history_t* history, WINDOW* chat_win, int chat_height) {

    if (history->line_offset > 0) {
        history->line_offset--;

        redraw_chat(history, chat_win, chat_height);
    }

}

/**
 * @brief Обработчик нажатия KEY_DOWN
 * 
 * Прокручивает сообщения вниз
 * 
 */
static void KEY_DOWN_handler(struct message_history_t* history, WINDOW* chat_win, int chat_height) {

    if (history->line_offset < history->count - chat_height) {
        history->line_offset++;

        redraw_chat(history, chat_win, chat_height);
    }

}

/**
 * @brief Обработчик нажатия KEY_LEFT
 * 
 * Перемещает курсор по буферу влево
 * 
 */
static void KEY_LEFT_hadler(int* pos) {

    if (*pos > 0) {
        (*pos)--;
    }

}

/**
 * @brief Обработчик нажатия KEY_RIGHT
 * 
 * Перемещает курсор по буферу вправо
 * 
 */
static void KEY_RIGHT_handler(int* pos, char* buffer) {

    if (*pos < (int) strlen(buffer)) {
        (*pos)++;
    }

}

/**
 * @brief Обработчик нажатия KEY_BACKSPACE
 * 
 * Удаляет символ слева от курсора
 *  
 */
static void KEY_BACKSPACE_handler(int* pos, char* buffer) {
    
    if (*pos > 0) { 
/*
    &buffer[*pos - 1] - символ слева от курсора
    &buffer[*pos] - символ справа от курсора
    strlen(buffer) - *pos + 1 - все символы справа от курсора
*/
        memmove(&buffer[*pos - 1], &buffer[*pos], strlen(buffer) - *pos + 1);
        
        (*pos)--;
    }
}

/**
 * @brief Проверка ввода команды на отключение от сервера
 * 
 * @return int 0 в случае успеха, -1 при ошибке 
 */
static int disconnecting_from_server(int fd, char* buffer) {
    
    if (strcmp(buffer, "!quit") == 0) {

        ssize_t count_of_bytes = send(fd, "!quit", strlen("!quit"), 0);

        if (count_of_bytes <= 0) {
            perror("disconnecting_from_server: send");
        }

        return 0;  
    }

    return -1;
}

/**
 * @brief Обработчик нажатия ENTER 
 * 
 * Отправляет на сервер сообщение и выводит его в чат
 * 
 * @return int 0 в случае успеха, -1 при ошибке
 */
static int ENTER_handler(struct message_history_t* history, WINDOW* chat_win, int chat_height, int fd, int* pos, char* buffer) {
    
    if (*pos > 0) {
        char message[MESSAGE_SIZE] = {0};

        if (disconnecting_from_server(fd, buffer) == 0) {
            return -1;
        }

        ssize_t count_of_bytes = send(fd, buffer, *pos + 1, 0);

        if (count_of_bytes <= 0) {
            perror("main: send");

            return -1;
        }

        snprintf(message, MESSAGE_SIZE, "You: %s", buffer);
        
        add_message(history, chat_height, message, GREEN);
        redraw_chat(history, chat_win, chat_height);

        memset(buffer, 0, MESSAGE_SIZE);

        *pos = 0;
    }

    return 0;
}

/**
 * @brief Добавление символа в буфер и смещение курсора
 */
static void entering_symbol(int ch, int* pos, char* buffer) {
             
    if (isprint(ch) && *pos < MESSAGE_SIZE - 1) {
        memmove(&buffer[*pos + 1], &buffer[*pos], strlen(buffer) - *pos + 1);
        
        buffer[*pos] = ch;
        
        (*pos)++;
    }

}

/**
 * @brief Отображениие буфера
 */
static void display_input_buffer(WINDOW* input_win, char* buffer, int cur_pos) {
    werase(input_win);
   
    box(input_win, 0, 0);
    
    int max_x = getmaxx(input_win) - 5;  
    int len = strlen(buffer);
    
    if (len <= max_x) {
        mvwprintw(input_win, 1, 1, ">%s", buffer);
        
        wmove(input_win, 1, 2 + cur_pos);
    } else {
        mvwprintw(input_win, 1, 1, ">...%s", buffer + len - max_x + 2);
                
        wmove(input_win, 1, max_x + 3);
    }
    
    wrefresh(input_win);
}
 
int input_handler(struct message_history_t* history, struct windows_t* wins, int ch, int* pos, int fd, char* buffer) {
  
    switch (ch) {
        case KEY_UP:
            KEY_UP_handler(history, wins->chat_win, wins->chat_height);

            break;
        
        case KEY_DOWN:
            KEY_DOWN_handler(history, wins->chat_win, wins->chat_height);

            break;
        
        case KEY_LEFT:
            KEY_LEFT_hadler(pos);          
  
            break;

        case KEY_RIGHT:
            KEY_RIGHT_handler(pos, buffer);
            
            break;

        case KEY_BACKSPACE: case 8:
            KEY_BACKSPACE_handler(pos, buffer);

            break;
        
        case '\n':
            
            if (ENTER_handler(history, wins->chat_win, wins->chat_height, fd, pos, buffer) != 0) {
                return -1;
            }

            break;

        default:
            entering_symbol(ch, pos, buffer);

            break;
    
    }

    display_input_buffer(wins->input_win, buffer, *pos);

    return 0;
}

