#include <math.h>
#include <stddef.h>
#include <limits.h>

#include "ball.h"
#include "bricks.h"

#define BALL_BASE_SPEED 3
#define BALL_MIN_SPEED  1
#define PADDLE_DEFAULT_WIDTH 8
#define PADDLE_MAX_WIDTH (FIELD_W - 2)

static double clamp_double(double value, double min_value, double max_value)
{
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

void ball_reset(Game *g)
{
    if (g == NULL) {
        return;
    }

    if (g->paddle.width < 1) {
        g->paddle.width = PADDLE_DEFAULT_WIDTH;
    }
    if (g->paddle.width > PADDLE_MAX_WIDTH) {
        g->paddle.width = PADDLE_MAX_WIDTH;
    }

    if (g->paddle.x < 1 ||
        g->paddle.x + g->paddle.width > FIELD_W - 1) {
        g->paddle.x = (FIELD_W - g->paddle.width) / 2;
    }
    if (g->paddle.y < 1 || g->paddle.y > FIELD_H - 2) {
        g->paddle.y = FIELD_H - 3;
    }

    g->ball.x = g->paddle.x + g->paddle.width / 2.0;
    g->ball.y = g->paddle.y - 1.0;
    g->ball.dx = 0.55;
    g->ball.dy = -0.835;
    g->ball.speed = BALL_BASE_SPEED;
    g->ball.bounces = 0;
}

int ball_step(Game *g)
{
    if (g == NULL) {
        return 1;
    }

    Ball *ball = &g->ball;
    if (ball->speed < BALL_MIN_SPEED) {
        ball->speed = BALL_MIN_SPEED;
    }

    const double scale = (double)ball->speed / (double)BALL_BASE_SPEED;
    const double old_x = ball->x;
    const double old_y = ball->y;
    double new_x = old_x + ball->dx * scale;
    double new_y = old_y + ball->dy * scale;

    /* Левая и правая стенки. Колонки 0 и FIELD_W-1 заняты рамкой. */
    if (new_x < 1.0) {
        new_x = 1.0;
        ball->dx = fabs(ball->dx);
        ++ball->bounces;
    } else if (new_x > FIELD_W - 2.0) {
        new_x = FIELD_W - 2.0;
        ball->dx = -fabs(ball->dx);
        ++ball->bounces;
    }

    /* Верхняя стенка. */
    if (new_y < 1.0) {
        new_y = 1.0;
        ball->dy = fabs(ball->dy);
        ++ball->bounces;
    }

    /* Столкновение с кирпичом. */
    Brick destroyed;
    int reflect_x = 0;
    int reflect_y = 0;
    if (bricks_hit(g, old_x, old_y, new_x, new_y,
                   &destroyed, &reflect_x, &reflect_y)) {
        if (reflect_x) {
            ball->dx = -ball->dx;
        }
        if (reflect_y) {
            ball->dy = -ball->dy;
        }
        if (!reflect_x && !reflect_y) {
            ball->dy = -ball->dy;
        }

        ++ball->bounces;
        if (g->score <= INT_MAX - 10) {
            g->score += 10;
        }
        bonus_spawn(g, &destroyed);
    }

    /* Платформа ловит мяч, который движется вниз и пересёк её линию. */
    if (ball->dy > 0.0 && old_y < g->paddle.y &&
        new_y >= g->paddle.y &&
        new_x >= g->paddle.x - 0.5 &&
        new_x <= g->paddle.x + g->paddle.width - 0.5) {

        const double center = g->paddle.x + g->paddle.width / 2.0;
        double offset = (new_x - center) / (g->paddle.width / 2.0);
        offset = clamp_double(offset, -1.0, 1.0);

        ball->dx = offset * 0.9;
        ball->dy = -sqrt(1.0 - ball->dx * ball->dx);
        new_y = g->paddle.y - 0.1;
        ++ball->bounces;
    }

    ball->x = new_x;
    ball->y = new_y;

    /* Мяч ниже нижней границы поля — потеря жизни обрабатывается уровнем. */
    if (ball->y > FIELD_H - 2.0) {
        return 1;
    }

    return 0;
}

void bonus_spawn(Game *g, const Brick *b)
{
    if (g == NULL || b == NULL || b->bonus == BONUS_NONE) {
        return;
    }

    for (int i = 0; i < MAX_BONUSES; ++i) {
        Bonus *bonus = &g->bonuses[i];
        if (bonus->active) {
            continue;
        }

        bonus->x = b->x + BRICK_W / 2;
        bonus->y = b->y;
        bonus->active = 1;
        bonus->type = b->bonus;
        return;
    }
}

void bonus_step(Game *g)
{
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < MAX_BONUSES; ++i) {
        Bonus *bonus = &g->bonuses[i];
        if (!bonus->active) {
            continue;
        }

        ++bonus->y;

        if (bonus->y >= g->paddle.y) {
            const int caught = (bonus->x >= g->paddle.x &&
                                bonus->x < g->paddle.x + g->paddle.width);
            if (caught) {
                switch (bonus->type) {
                case BONUS_WIDE: {
                    const int old_center = g->paddle.x + g->paddle.width / 2;
                    g->paddle.width += 4;
                    if (g->paddle.width > PADDLE_MAX_WIDTH) {
                        g->paddle.width = PADDLE_MAX_WIDTH;
                    }
                    g->paddle.x = old_center - g->paddle.width / 2;
                    g->paddle.x = (int)clamp_double(g->paddle.x, 1,
                                                    FIELD_W - 1 - g->paddle.width);
                    break;
                }
                case BONUS_LIFE:
                    ++g->lives;
                    break;
                case BONUS_SLOW:
                    if (g->ball.speed > BALL_MIN_SPEED) {
                        --g->ball.speed;
                    }
                    break;
                case BONUS_NONE:
                default:
                    break;
                }
            }
            bonus->active = 0;
            continue;
        }

        if (bonus->y >= FIELD_H - 2) {
            bonus->active = 0;
        }
    }
}
