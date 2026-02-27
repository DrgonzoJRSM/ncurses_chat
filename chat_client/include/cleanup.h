#ifndef CLEANUP_H
#define CLEANUP_H

#include "common.h"

/**
 * @brief Очистка, освобождение и остановка всех ресурсов чата
 */
void cleanup(struct message_history_t* history, struct windows_t* wins, atomic_int* keep_working, pthread_t pthread, int fd);

#endif