#ifndef NAME_H
#define NAME_H

#include "common.h"

/**
 * @brief Получение имени от пользователя и его отправка на сервер
 *  
 * @return int 0 в случае успеха, -1 при ошибке 
 */
int send_name(struct message_history_t* history, struct windows_t* wins, int fd);

#endif