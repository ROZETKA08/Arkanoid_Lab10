#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "render.h"
#include "bricks.h"
#include "menu.h"

#define BAR_W 12   /* ширина полоски разрушения */

void paddle_move(Game *g, int dir)
{
    if (g == NULL) {
        return;
    }

    int step = 2;
    if (dir < 0) {
        g->paddle.x -= step;
    } else if (dir > 0) {
        g->paddle.x += step;
    }

    if (g->paddle.x < 1) {
        g->paddle.x = 1;
    }
    if (g->paddle.x + g->paddle.width > FIELD_W - 1) {
        g->paddle.x = FIELD_W - 1 - g->paddle.width;
    }
}

int destroyed_percent(const Game *g)
{
    if (g == NULL || g->brick_count <= 0) {
        return 0;
    }

    int destroyed = g->brick_count - g->bricks_alive;
    if (destroyed < 0) {
        destroyed = 0;
    }
    if (destroyed > g->brick_count) {
        destroyed = g->brick_count;
    }

    return (destroyed * 100) / g->brick_count;
}

void render_game(const Game *g)
{
    if (g == NULL) {
        return;
    }

    char canvas[FIELD_H][FIELD_W];

    /* Сначала кирпичи: bricks_draw_to заливает всё поле пробелами,
       поэтому рамку нужно рисовать только после неё. */
    bricks_draw_to(g, canvas);

    for (int r = 0; r < FIELD_H; ++r) {
        for (int c = 0; c < FIELD_W; ++c) {
            if (r == 0 || r == FIELD_H - 1) {
                canvas[r][c] = '-';
            } else if (c == 0 || c == FIELD_W - 1) {
                canvas[r][c] = '|';
            }
        }
    }
    canvas[0][0] = '+';
    canvas[0][FIELD_W - 1] = '+';
    canvas[FIELD_H - 1][0] = '+';
    canvas[FIELD_H - 1][FIELD_W - 1] = '+';

    for (int i = 0; i < MAX_BONUSES; ++i) {
        if (!g->bonuses[i].active) {
            continue;
        }
        int bx = g->bonuses[i].x;
        int by = g->bonuses[i].y;
        if (bx >= 1 && bx < FIELD_W - 1 && by >= 1 && by < FIELD_H - 1) {
            char ch = '?';
            if (g->bonuses[i].type == BONUS_WIDE) {
                ch = 'W';
            } else if (g->bonuses[i].type == BONUS_LIFE) {
                ch = 'L';
            } else if (g->bonuses[i].type == BONUS_SLOW) {
                ch = 'S';
            }
            canvas[by][bx] = ch;
        }
    }

    if (g->paddle.y >= 1 && g->paddle.y < FIELD_H - 1) {
        for (int i = 0; i < g->paddle.width; ++i) {
            int px = g->paddle.x + i;
            if (px >= 1 && px < FIELD_W - 1) {
                canvas[g->paddle.y][px] = '=';
            }
        }
    }

    int ball_x = (int)(g->ball.x + 0.5);
    int ball_y = (int)(g->ball.y + 0.5);
    if (ball_x >= 1 && ball_x < FIELD_W - 1 &&
        ball_y >= 1 && ball_y < FIELD_H - 1) {
        canvas[ball_y][ball_x] = 'O';
    }

    /* Курсор в начало без очистки экрана: так картинка не мерцает. */
    printf("\033[H");

    for (int row = 0; row < FIELD_H; ++row) {
        fwrite(canvas[row], 1, FIELD_W, stdout);
        printf("\033[K\n");
    }

    /* Строки статуса в формате из задания. */
    int percent = destroyed_percent(g);
    int filled = (percent * BAR_W) / 100;

    printf("уровень %d жизни %d очки %d\033[K\n",
           g->level, g->lives, g->score);
    for (int i = 0; i < BAR_W; ++i) {
        fputs(i < filled ? "█" : "░", stdout);
    }
    printf(" кирпичей %d из %d (разрушено %d%%)\033[K\n",
           g->bricks_alive, g->brick_count, percent);
    printf("мяч: скорость %d, отскоков %d\033[K\n",
           g->ball.speed, g->ball.bounces);
    printf("A/D или стрелки - платформа, Q - выход\033[K\n");
    fflush(stdout);
}

static int is_blank_line(const char *s)
{
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        ++s;
    }
    return 1;
}

Status records_load(const char *filename, Record rec[], int *count)
{
    if (filename == NULL || rec == NULL || count == NULL) {
        return ERR_OPEN;
    }

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return ERR_OPEN;
    }

    char line[256];
    int n = 0;
    int has_lines = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        if (is_blank_line(line)) {
            continue;
        }
        has_lines = 1;

        char name_buf[128];
        char extra[32];
        int lvl = 0;
        int sc = 0;

        int parsed = sscanf(line, "%127s %d %d %31s", name_buf, &lvl, &sc, extra);
        if (parsed != 3) {
            fclose(f);
            return ERR_FORMAT;
        }
        if (strlen(name_buf) >= NAME_LEN || lvl < 1 || sc < 0) {
            fclose(f);
            return ERR_NUMBER;
        }

        if (n < MAX_RECORDS) {
            strncpy(rec[n].name, name_buf, NAME_LEN - 1);
            rec[n].name[NAME_LEN - 1] = '\0';
            rec[n].level = lvl;
            rec[n].score = sc;
            ++n;
        }
    }

    fclose(f);

    if (!has_lines) {
        return ERR_EMPTY;
    }

    *count = n;
    return OK;
}

Status records_save(const char *filename, const Record rec[], int count)
{
    if (filename == NULL || rec == NULL || count < 0) {
        return ERR_OPEN;
    }

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return ERR_OPEN;
    }

    int limit = (count > MAX_RECORDS) ? MAX_RECORDS : count;
    for (int i = 0; i < limit; ++i) {
        if (fprintf(f, "%s %d %d\n", rec[i].name, rec[i].level, rec[i].score) < 0) {
            fclose(f);
            return ERR_OPEN;
        }
    }

    fclose(f);
    return OK;
}

static int cmp_records(const void *a, const void *b)
{
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    if (rb->score != ra->score) {
        return rb->score - ra->score;
    }
    return rb->level - ra->level;
}

void records_add(Record rec[], int *count, const char *name, int level, int score)
{
    if (rec == NULL || count == NULL || name == NULL) {
        return;
    }

    Record temp[MAX_RECORDS + 1];
    int n = *count;
    if (n < 0) {
        n = 0;
    }
    if (n > MAX_RECORDS) {
        n = MAX_RECORDS;
    }

    for (int i = 0; i < n; ++i) {
        temp[i] = rec[i];
    }

    strncpy(temp[n].name, name, NAME_LEN - 1);
    temp[n].name[NAME_LEN - 1] = '\0';
    if (temp[n].name[0] == '\0') {
        strcpy(temp[n].name, "Player");
    }
    temp[n].level = level;
    temp[n].score = score;
    ++n;

    qsort(temp, (size_t)n, sizeof(Record), cmp_records);

    if (n > MAX_RECORDS) {
        n = MAX_RECORDS;
    }
    for (int i = 0; i < n; ++i) {
        rec[i] = temp[i];
    }
    *count = n;
}