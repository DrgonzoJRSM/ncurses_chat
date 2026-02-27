#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include "common.h"

/**
 * @brief Обработчик ввода сообщений  
 *  
 * @param ch Введенный символ 
 * @param pos Позиция курсора в сообщении
 * @return int 0 в случае успеха, -1 при ошибке 
 */
int input_handler(struct message_history_t* history, struct windows_t* wins, int ch, int* pos, int fd, char* buffer);

#endif