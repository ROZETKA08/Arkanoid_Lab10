#ifndef RENDER_H
#define RENDER_H
#include "types.h"

// Нарисовать поле, платформу, мяч и строки статуса из задания 
void render_game(const Game *g);

// Сдвинуть платформу: dir = -1 влево, +1 вправо; не выходить за поле. 
void paddle_move(Game *g, int dir);

// Процент разрушенных кирпичей, 0..100.
int destroyed_percent(const Game *g);

// Рекорды из файла (records.txt). Статусы как у levels_load.
Status records_load(const char *filename, Record rec[], int *count);
Status records_save(const char *filename, const Record rec[], int count);

// Добавить результат, отсортировать по очкам, оставить MAX_RECORDS лучших.
void records_add(Record rec[], int *count, const char *name, int level, int score);

#endif