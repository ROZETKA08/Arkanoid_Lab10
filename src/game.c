#include <stdio.h>
#include <unistd.h>

#include "game.h"
#include "types.h"
#include "ball.h"
#include "input.h"
#include "levels.h"
#include "menu.h"
#include "render.h"

#define TICK_US      60000   /* длительность одного такта, 60 мс */
#define BONUS_EVERY  3       /* бонус падает на клетку раз в 3 такта */

typedef enum { RESULT_QUIT, RESULT_LOST, RESULT_WON } GameResult;

/* ---------- Игровой цикл одного уровня ---------- */

static GameResult play_level(Game *g)
{
    int launched = 0;     /* мяч уже запущен? */
    int tick = 0;
    GameResult result = RESULT_QUIT;
    int running = 1;

    printf("\033[2J");    /* один раз очистить экран */

    while (running) {
        /* 1. ввод: разобрать все нажатия, накопившиеся за такт */
        int key;
        while ((key = input_key()) != KEY_NONE) {
            if (key == 'q' || key == 'Q' || key == KEY_ESC) {
                result = RESULT_QUIT;
                running = 0;
            } else if (key == KEY_LEFT || key == 'a' || key == 'A') {
                paddle_move(g, -1);
            } else if (key == KEY_RIGHT || key == 'd' || key == 'D') {
                paddle_move(g, +1);
            } else if (key == ' ') {
                launched = 1;
            }
        }
        if (!running) {
            break;
        }

        /* 2. логика */
        if (!launched) {
            /* мяч стоит на платформе и едет вместе с ней */
            g->ball.x = g->paddle.x + g->paddle.width / 2.0;
            g->ball.y = g->paddle.y - 1.0;
        } else {
            if (ball_step(g)) {             /* мяч упал */
                if (game_lose_life(g)) {    /* жизни кончились */
                    result = RESULT_LOST;
                    break;
                }
                launched = 0;               /* мяч снова на платформе */
            }
            if (tick % BONUS_EVERY == 0) {
                bonus_step(g);
            }
        }

        if (g->bricks_alive == 0) {
            result = RESULT_WON;
            break;
        }

        /* 3. рисуем и ждём следующий такт */
        render_game(g);
        if (!launched) {
            printf("Пробел - запустить мяч\033[K\n");
        } else {
            printf("\033[K\n");
        }
        fflush(stdout);
        ++tick;
        usleep(TICK_US);
    }

    return result;
}

/* ---------- Серия уровней ---------- */

static void run_levels(Game *g, int first_level, int level_count)
{
    if (input_init() != 0) {
        printf("Для игры нужен терминал: запустите ./arkanoid напрямую.\n");
        return;
    }

    for (int level = first_level; level <= level_count; ++level) {
        Status st = levels_load(LEVELS_FILE, level, g);
        if (st != OK) {
            input_close();
            printf("Ошибка при загрузке уровня %d из %s: %s\n",
                   level, LEVELS_FILE, status_text(st));
            return;
        }

        GameResult result = play_level(g);
        input_close();
        printf("\033[2J\033[H");

        if (result == RESULT_QUIT) {
            printf("Вы вышли из игры. Очки: %d\n", g->score);
            return;
        }
        if (result == RESULT_LOST) {
            printf("Игра окончена. Очки: %d\n", g->score);
            return;
        }

        /* уровень пройден */
        if (level == level_count) {
            printf("Победа! Все уровни пройдены. Очки: %d\n", g->score);
            return;
        }
        printf("Уровень %d пройден! Очки: %d\n", level, g->score);
        wait_enter();
        if (input_init() != 0) {
            return;
        }
    }
}

int game_run(int first_level, int level_count, int *reached_level)
{
    Game g;
    game_new(&g);          /* level = 1, lives = 3, score = 0 */
    run_levels(&g, first_level, level_count);

    if (reached_level != NULL) {
        *reached_level = g.level;
    }
    return g.score;
}