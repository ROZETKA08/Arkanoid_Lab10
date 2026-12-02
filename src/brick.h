#ifndef BRICKS_H
#define BRICKS_H
#include "types.h"

// Убрать все кирпичи (brick_count = bricks_alive = 0).
void bricks_clear(Game *g);

// Добавить кирпич в клетку (x, y). Вернуть 0, если ок, -1, если нет места. 
int bricks_add(Game *g, int x, int y, BonusType bonus);

// Есть ли целый кирпич в клетке (x, y)? Если да: пометить разбитым,
// уменьшить bricks_alive и вернуть его индекс, иначе вернуть -1.
int bricks_hit(Game *g, int x, int y);

// Нарисовать рамку поля FIELD_W x FIELD_H.
void field_draw_frame(void);

#endif