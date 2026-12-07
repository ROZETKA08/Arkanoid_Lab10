#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "levels.h"
#include "bricks.h"
#include "ball.h"

#define DEFAULT_LIVES        3
#define PADDLE_DEFAULT_WIDTH 8

void game_new(Game *g)
{
    if (g == NULL) {
        return;
    }

    memset(g, 0, sizeof(Game));
    g->level = 1;
    g->lives = DEFAULT_LIVES;
    g->score = 0;

    g->paddle.width = PADDLE_DEFAULT_WIDTH;
    g->paddle.x = (FIELD_W - g->paddle.width) / 2;
    g->paddle.y = FIELD_H - 3;

    ball_reset(g);
}

static Status parse_level_line(const char *line, int *lvl, int *x, int *y, int *bonus)
{
    const char *p = line;
    int vals[4];

    for (int i = 0; i < 4; ++i) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            ++p;
        }
        if (*p == '\0') {
            return ERR_FORMAT;
        }

        char *end = NULL;
        errno = 0;
        long v = strtol(p, &end, 10);
        if (end == p) {
            return ERR_FORMAT;
        }
        if (*end != '\0' && !isspace((unsigned char)*end)) {
            return ERR_FORMAT;
        }
        if (errno == ERANGE || v < -100000 || v > 100000) {
            return ERR_NUMBER;
        }
        vals[i] = (int)v;
        p = end;
    }

    while (*p != '\0' && isspace((unsigned char)*p)) {
        ++p;
    }
    if (*p != '\0') {
        return ERR_FORMAT;
    }

    if (vals[0] < 1 || vals[0] > MAX_LEVELS) {
        return ERR_NUMBER;
    }
    if (vals[3] < BONUS_NONE || vals[3] > BONUS_SLOW) {
        return ERR_NUMBER;
    }

    *lvl   = vals[0];
    *x     = vals[1];
    *y     = vals[2];
    *bonus = vals[3];
    return OK;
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

Status levels_count(const char *filename, int *count)
{
    if (filename == NULL || count == NULL) {
        return ERR_OPEN;
    }

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return ERR_OPEN;
    }

    char line[256];
    int max_lvl = 0;
    int valid_lines = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        if (is_blank_line(line)) {
            continue;
        }
        int lvl, x, y, bonus;
        Status st = parse_level_line(line, &lvl, &x, &y, &bonus);
        if (st != OK) {
            fclose(f);
            return st;
        }
        if (lvl > max_lvl) {
            max_lvl = lvl;
        }
        ++valid_lines;
    }

    fclose(f);

    if (valid_lines == 0) {
        return ERR_EMPTY;
    }

    *count = max_lvl;
    return OK;
}

Status levels_load(const char *filename, int level, Game *g)
{
    if (filename == NULL || g == NULL) {
        return ERR_OPEN;
    }
    if (level < 1 || level > MAX_LEVELS) {
        return ERR_NUMBER;
    }

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return ERR_OPEN;
    }

    bricks_clear(g);
    for (int i = 0; i < MAX_BONUSES; ++i) {
        g->bonuses[i].active = 0;
    }

    char line[256];
    int valid_lines = 0;
    int loaded_bricks = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        if (is_blank_line(line)) {
            continue;
        }
        int lvl, x, y, bonus;
        Status st = parse_level_line(line, &lvl, &x, &y, &bonus);
        if (st != OK) {
            fclose(f);
            return st;
        }
        ++valid_lines;

        if (lvl == level) {
            if (!bricks_add(g, x, y, (BonusType)bonus)) {
                fclose(f);
                return ERR_NUMBER;
            }
            ++loaded_bricks;
        }
    }

    fclose(f);

    if (valid_lines == 0 || loaded_bricks == 0) {
        return ERR_EMPTY;
    }

    g->level = level;
    g->paddle.width = PADDLE_DEFAULT_WIDTH;
    g->paddle.x = (FIELD_W - g->paddle.width) / 2;
    g->paddle.y = FIELD_H - 3;
    ball_reset(g);

    return OK;
}

int game_lose_life(Game *g)
{
    if (g == NULL) {
        return 1;
    }

    if (g->lives > 0) {
        --g->lives;
    }

    if (g->lives <= 0) {
        g->lives = 0;
        return 1;
    }

    for (int i = 0; i < MAX_BONUSES; ++i) {
        g->bonuses[i].active = 0;
    }
    ball_reset(g);
    return 0;
}
