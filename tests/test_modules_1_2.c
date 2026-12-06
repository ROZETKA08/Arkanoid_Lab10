#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "bricks.h"
#include "ball.h"

int main(void)
{
    Game g = {0};
    g.paddle.x = 15;
    g.paddle.y = FIELD_H - 3;
    g.paddle.width = 8;
    g.lives = 3;

    bricks_init_default(&g, 4, 8);
    assert(g.brick_count == 32);
    assert(g.bricks_alive == 32);

    bricks_clear(&g);
    assert(g.brick_count == 0 && g.bricks_alive == 0);
    assert(bricks_add(&g, 10, 5, BONUS_WIDE) == 1);
    assert(bricks_add(&g, 11, 5, BONUS_NONE) == 0); /* overlap */

    g.ball.x = 11.0;
    g.ball.y = 6.0;
    g.ball.dx = 0.0;
    g.ball.dy = -1.0;
    g.ball.speed = 3;
    g.ball.bounces = 0;
    g.score = 0;

    assert(ball_step(&g) == 0);
    assert(g.bricks_alive == 0);
    assert(g.score == 10);
    assert(g.ball.bounces == 1);
    assert(g.bonuses[0].active == 1);
    assert(g.bonuses[0].type == BONUS_WIDE);

    /* Падающий бонус ловится платформой и расширяет её. */
    g.bonuses[0].y = g.paddle.y - 1;
    g.bonuses[0].x = g.paddle.x + 2;
    int old_width = g.paddle.width;
    bonus_step(&g);
    assert(g.paddle.width == old_width + 4);
    assert(g.bonuses[0].active == 0);

    puts("OK: bricks, collision, scoring and bonus test passed");
    return 0;
}
