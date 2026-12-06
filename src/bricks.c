#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bricks.h"

#define BRICK_ROWS_MAX 8
#define BRICK_COLS_MAX ((FIELD_W - 2) / BRICK_W)

void bricks_clear(Game *g)
{
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < MAX_BRICKS; ++i) {
        g->bricks[i].x = 0;
        g->bricks[i].y = 0;
        g->bricks[i].alive = 0;
        g->bricks[i].bonus = BONUS_NONE;
    }

    g->brick_count = 0;
    g->bricks_alive = 0;
}

int bricks_add(Game *g, int x, int y, BonusType bonus)
{
    if (g == NULL || g->brick_count < 0 || g->brick_count >= MAX_BRICKS) {
        return 0;
    }

    /* Кирпич должен целиком помещаться внутри рамки и выше платформы. */
    if (x < 1 || x + BRICK_W - 1 > FIELD_W - 2 ||
        y < 1 || y > FIELD_H - 5) {
        return 0;
    }

    if (bonus < BONUS_NONE || bonus > BONUS_SLOW) {
        return 0;
    }

    /* Не допускаем наложения живых кирпичей. */
    for (int i = 0; i < g->brick_count; ++i) {
        const Brick *current = &g->bricks[i];
        if (!current->alive) {
            continue;
        }

        int same_row = (current->y == y);
        int overlap = (x < current->x + BRICK_W) &&
                      (x + BRICK_W > current->x);
        if (same_row && overlap) {
            return 0;
        }
    }

    Brick *brick = &g->bricks[g->brick_count];
    brick->x = x;
    brick->y = y;
    brick->alive = 1;
    brick->bonus = bonus;

    ++g->brick_count;
    ++g->bricks_alive;
    return 1;
}

void bricks_init_default(Game *g, int rows, int columns)
{
    if (g == NULL) {
        return;
    }

    bricks_clear(g);

    if (rows < 1) {
        rows = 1;
    }
    if (rows > BRICK_ROWS_MAX) {
        rows = BRICK_ROWS_MAX;
    }
    if (columns < 1) {
        columns = 1;
    }
    if (columns > BRICK_COLS_MAX) {
        columns = BRICK_COLS_MAX;
    }

    const int total_width = columns * BRICK_W;
    const int first_x = (FIELD_W - total_width) / 2;
    const int first_y = 2;

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            BonusType bonus = BONUS_NONE;
            int roll = rand() % 100;

            /* 15% шанс получить один из трёх бонусов. */
            if (roll < 5) {
                bonus = BONUS_WIDE;
            } else if (roll < 10) {
                bonus = BONUS_LIFE;
            } else if (roll < 15) {
                bonus = BONUS_SLOW;
            }

            (void)bricks_add(g,
                             first_x + col * BRICK_W,
                             first_y + row * 2,
                             bonus);
        }
    }
}

void bricks_draw_to(const Game *g, char canvas[FIELD_H][FIELD_W])
{
    if (canvas == NULL) {
        return;
    }

    for (int y = 0; y < FIELD_H; ++y) {
        memset(canvas[y], ' ', FIELD_W);
    }

    if (g == NULL) {
        return;
    }

    for (int i = 0; i < g->brick_count && i < MAX_BRICKS; ++i) {
        const Brick *brick = &g->bricks[i];
        if (!brick->alive || brick->y < 0 || brick->y >= FIELD_H ||
            brick->x < 0 || brick->x + BRICK_W > FIELD_W) {
            continue;
        }

        memcpy(&canvas[brick->y][brick->x], "[##]", BRICK_W);
    }
}

void bricks_draw(const Game *g)
{
    char canvas[FIELD_H][FIELD_W];
    bricks_draw_to(g, canvas);

    putchar('+');
    for (int x = 0; x < FIELD_W; ++x) {
        putchar('-');
    }
    puts("+");

    for (int y = 0; y < FIELD_H; ++y) {
        putchar('|');
        for (int x = 0; x < FIELD_W; ++x) {
            putchar(canvas[y][x]);
        }
        puts("|");
    }

    putchar('+');
    for (int x = 0; x < FIELD_W; ++x) {
        putchar('-');
    }
    puts("+");
}

int bricks_hit(Game *g,
               double old_x, double old_y,
               double new_x, double new_y,
               Brick *destroyed,
               int *reflect_x, int *reflect_y)
{
    if (reflect_x != NULL) {
        *reflect_x = 0;
    }
    if (reflect_y != NULL) {
        *reflect_y = 0;
    }

    if (g == NULL) {
        return 0;
    }

    for (int i = 0; i < g->brick_count && i < MAX_BRICKS; ++i) {
        Brick *brick = &g->bricks[i];
        if (!brick->alive) {
            continue;
        }

        /* Мяч рассматривается как точка; кирпич имеет размер BRICK_W x 1. */
        const double left = (double)brick->x - 0.5;
        const double right = (double)(brick->x + BRICK_W) - 0.5;
        const double top = (double)brick->y - 0.5;
        const double bottom = (double)brick->y + 0.5;

        const int inside_next = (new_x >= left && new_x <= right &&
                                 new_y >= top && new_y <= bottom);
        if (!inside_next) {
            continue;
        }

        const int came_from_side = (old_x < left || old_x > right);
        const int came_from_top_bottom = (old_y < top || old_y > bottom);

        if (came_from_side && reflect_x != NULL) {
            *reflect_x = 1;
        }
        if (came_from_top_bottom && reflect_y != NULL) {
            *reflect_y = 1;
        }

        /* Если мяч оказался внутри кирпича (например, удар в угол),
           безопаснее отразить его по обеим осям. */
        if (!came_from_side && !came_from_top_bottom) {
            if (reflect_x != NULL) {
                *reflect_x = 1;
            }
            if (reflect_y != NULL) {
                *reflect_y = 1;
            }
        } else if (came_from_side && came_from_top_bottom) {
            if (reflect_x != NULL) {
                *reflect_x = 1;
            }
            if (reflect_y != NULL) {
                *reflect_y = 1;
            }
        }

        if (destroyed != NULL) {
            *destroyed = *brick;
        }

        brick->alive = 0;
        if (g->bricks_alive > 0) {
            --g->bricks_alive;
        }
        return 1;
    }

    return 0;
}
