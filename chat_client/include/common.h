#ifndef COMMON_H
#define COMMON_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>
#include <stdatomic.h>  
#include <time.h>
#include <ctype.h>
#include <ncurses.h>

#define PORT                2024    
#define MESSAGE_SIZE        1024
#define MAX_NAME_LENGTH     32
#define MAX_MESSAGES_COUNT  100

#define INPUT_WIN_HEIGHT    3
#define STATUS_WIN_HEIGHT   1

/**
 * @brief Данные окон интерфейса
 */
struct windows_t {
    WINDOW* chat_win;                                   ///< Окно сообщений
    WINDOW* input_win;                                  ///< Окно ввода сообщения
    WINDOW* status_win;                                 ///< Окно статуса
    int chat_height;                                    ///< Размер окна сообщений
    int chat_width;                                     ///< Ширина интерфейса
};

/**
 * @brief Цвета сообщений
 */
enum colors {
    GREEN = 1,                                          
    YELLOW,                                             
    RED,                                                
    CYAN                                                
};

/**
 * @brief История сообщений чата
 */
struct message_history_t {
    struct {
        char message[MESSAGE_SIZE];
        enum colors color;
        int line_count;                                 
    } messages[MAX_MESSAGES_COUNT];                     ///< Сообщения, их цвета и количество занимаемых строк
    
    int count;                                          ///< Количество сообщений
    int line_offset;                                         ///< Смещение сообщений
    pthread_mutex_t mutex;                              
};

/**
 * @brief Данные для передачи в поток приема сообщений
 */
struct pthread_data_t {
    struct message_history_t* history;                  
    atomic_int* keep_working;                           ///< Атомарная переменная для выхода из циклв
    int chat_height;                                    
    int fd;                                             ///< Дескриптор клиента
};

#endif