#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "types.h"
#include "menu.h"
#include "game.h"
#include "levels.h"
#include "render.h"

#define RECORDS_FILE "records.txt"

/* Попадает ли результат в таблицу рекордов? */
static int is_record(const Record rec[], int count, int score)
{
    if (score <= 0) {
        return 0;
    }
    if (count < MAX_RECORDS) {
        return 1;
    }
    for (int i = 0; i < count; ++i) {
        if (score > rec[i].score) {
            return 1;
        }
    }
    return 0;
}

/* После игры: спросить имя, добавить рекорд и сохранить файл. */
static void save_record(Record rec[], int *count, int score, int level)
{
    if (!is_record(rec, *count, score)) {
        return;
    }

    char name[NAME_LEN];
    printf("\nНовый рекорд! Очки: %d, уровень: %d\n", score, level);
    read_name("Ваше имя: ", name, sizeof(name));

    records_add(rec, count, name, level, score);
    Status st = records_save(RECORDS_FILE, rec, *count);
    if (st != OK) {
        printf("Не удалось сохранить %s: %s\n", RECORDS_FILE, status_text(st));
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    /* Уровни: проверяем файл целиком до показа меню. */
    int level_count = 0;
    Status st = levels_count(LEVELS_FILE, &level_count);
    if (st != OK) {
        printf("Ошибка в файле %s: %s\n", LEVELS_FILE, status_text(st));
        if (st == ERR_OPEN) {
            printf("Запускайте ./arkanoid из корня проекта, где лежит %s\n", LEVELS_FILE);
        }
        return 1;
    }

    /* levels_count проверяет только формат строк, поэтому заранее пробуем
       загрузить каждый уровень: наложившиеся или не влезшие в поле кирпичи
       и пропущенные номера уровней обнаружатся до начала игры. */
    Game probe;
    game_new(&probe);
    for (int lvl = 1; lvl <= level_count; ++lvl) {
        st = levels_load(LEVELS_FILE, lvl, &probe);
        if (st != OK) {
            printf("Ошибка в уровне %d файла %s: %s\n", lvl, LEVELS_FILE, status_text(st));
            return 1;
        }
    }

    /* Рекорды: нет файла или он пустой - это нормально (первый запуск). */
    Record records[MAX_RECORDS];
    int record_count = 0;
    st = records_load(RECORDS_FILE, records, &record_count);
    if (st == ERR_FORMAT || st == ERR_NUMBER) {
        printf("Файл %s повреждён (%s), таблица рекордов начнётся заново.\n",
               RECORDS_FILE, status_text(st));
        record_count = 0;
        wait_enter();
    } else if (st != OK) {
        record_count = 0;
    }

    int run = 1;
    while (run) {
        int choice = menu_main();

        switch (choice) {
        case 1: {
            int reached = 1;
            int score = game_run(1, level_count, &reached);
            save_record(records, &record_count, score, reached);
            wait_enter();
            break;
        }
        case 2: {
            int level = menu_choose_level(level_count);
            if (level > 0) {
                int reached = level;
                int score = game_run(level, level_count, &reached);
                save_record(records, &record_count, score, reached);
            }
            if (level != -1) {
                wait_enter();
            }
            break;
        }
        case 3:
            menu_show_records(records, record_count);
            wait_enter();
            break;
        default:             /* 4 - выход, -1 - конец ввода */
            run = 0;
            break;
        }
    }
    printf("До встречи!\n");
    return 0;
}