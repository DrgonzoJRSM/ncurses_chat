#ifndef RECV_HANDLER_H
#define RECV_HANDLER_H

#include "common.h"

/**
 * @brief Обработчик приема сообщений от сервера
 * 
 * Для избежания блокировки основного потока прием сообщений вынесен в отдельный поток
 * 
 */
void* recv_handler(void* arg);

#endif