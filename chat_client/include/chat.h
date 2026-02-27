#ifndef CHAT_H
#define CHAT_H

#include "common.h"

/**
 * @brief Добавление сообщения в историю чата 
 */
void add_message(struct message_history_t* history, int chat_height, char* message, enum colors color);

/**
 * @brief Перерисовка окна сообщений 
 */
void redraw_chat(struct message_history_t* history, WINDOW* chat_win, int chat_height);

#endif