#ifndef UI_INIT_H
#define UI_INIT_H

#include "common.h"

/**
 * @brief Настройка параметров ncurses
 */
void ncurses_settings(void);

/**
 * @brief Инициализация и настройка окон чата 
 */
void create_windows(struct windows_t* wins); 

#endif