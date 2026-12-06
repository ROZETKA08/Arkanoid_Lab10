#ifndef BRICKS_H
#define BRICKS_H

#include "types.h"

/* Сбросить список кирпичей, не затрагивая остальные данные игры. */
void bricks_clear(Game *g);

/* Добавить кирпич. Возвращает 1 при успехе и 0 при некорректных данных/переполнении. */
int bricks_add(Game *g, int x, int y, BonusType bonus);

/* Создать стандартную раскладку кирпичей. Бонусы назначаются случайно. */
void bricks_init_default(Game *g, int rows, int columns);

/* Наложить кирпичи на символьное поле, которое затем дорисовывает render.c. */
void bricks_draw_to(const Game *g, char canvas[FIELD_H][FIELD_W]);

/* Самостоятельный вывод рамки и кирпичей (удобно для проверки модуля 1). */
void bricks_draw(const Game *g);

/*
 * Проверить столкновение мяча с кирпичом на отрезке от (old_x, old_y)
 * до (new_x, new_y). При попадании кирпич удаляется, его копия записывается
 * в destroyed, а reflect_x/reflect_y показывают, какую скорость отразить.
 * Возвращает 1, если кирпич разрушен, иначе 0.
 */
int bricks_hit(Game *g,
               double old_x, double old_y,
               double new_x, double new_y,
               Brick *destroyed,
               int *reflect_x, int *reflect_y);

#endif
