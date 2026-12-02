#ifndef LEVELS_H
#define LEVELS_H
#include "types.h"

// Новая игра: level = 1, lives = 3, score = 0. 
void game_new(Game *g);

// Узнать, сколько уровней в levels.txt. Статус: OK, ERR_OPEN, ERR_EMPTY,
// ERR_FORMAT, ERR_NUMBER (проверки для оценки 4). */
Status levels_count(const char *filename, int *count);

// Загрузить кирпичи уровня level из файла в g. Те же статусы.
Status levels_load(const char *filename, int level, Game *g);

// Отнять жизнь. Вернуть 1, если жизни кончились (игра окончена).
int game_lose_life(Game *g);

#endif