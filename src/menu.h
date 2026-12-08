#ifndef MENU_H
#define MENU_H
#include <stddef.h>
#include "types.h"

void clear_screen(void);
void wait_enter(void);

// Читает целое число от min до max. Повторяет запрос при ошибке.
// Вернёт -1, если ввод закончился (Ctrl+D). 
int  read_int(const char *prompt, int min, int max);

// Рисует главное меню, возвращает пункт 1..4 (или -1 при конце ввода).
int  menu_main(void);

// Спрашивает номер уровня 1..count, 0 - назад.
int  menu_choose_level(int count);

// Таблица рекордов.
void menu_show_records(const Record rec[], int count);

// Понятный текст для Status (для сообщений об ошибках чтения файлов).
const char *status_text(Status s);

// Спрашивает имя игрока. Пробелы заменяются на _, длина не больше size-1 байт
// (UTF-8 не режется посередине), пустое имя становится "Player".
void read_name(const char *prompt, char *out, size_t size);

#endif