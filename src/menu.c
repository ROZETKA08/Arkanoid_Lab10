#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"

#define MENU_W 30   // ширина рамки внутри

// Горизонтальная линия рамки: левый символ, 30 штук ═, правый символ
static void hline(const char *left, const char *right) {
    printf("%s", left);
    for (int i = 0; i < MENU_W; i++)
        printf("═");
    printf("%s\n", right);
}

void clear_screen(void) {
    printf("\033[2J\033[H");   // ANSI: очистить экран, курсор в начало
}

void wait_enter(void) {
    char line[64];
    printf("\nНажмите Enter...");
    fgets(line, sizeof(line), stdin);
}

int read_int(const char *prompt, int min, int max) {
    char line[64];

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;                       // конец ввода

        // строка не влезла в буфер: выбросить остаток и сообщить
        if (strchr(line, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Ошибка: слишком длинная строка\n");
            continue;
        }

        char *end;
        long v = strtol(line, &end, 10);
        if (end == line) {                   // ни одной цифры 
            printf("Ошибка: введите число\n");
            continue;
        }
        while (*end == ' ' || *end == '\t')
            end++;
        if (*end != '\n') {                  // после числа мусор: 5abc 
            printf("Ошибка: лишние символы после числа\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Ошибка: число должно быть от %d до %d\n", min, max);
            continue;
        }
        return (int)v;
    }
}

int menu_main(void) {
    clear_screen();
    hline("╔", "╗");
    printf("║       A R K A N O I D        ║\n");
    hline("╠", "╣");
    printf("║  1. Новая игра               ║\n");
    printf("║  2. Выбор уровня             ║\n");
    printf("║  3. Рекорды                  ║\n");
    printf("║  4. Выход                    ║\n");
    hline("╚", "╝");
    return read_int("Ваш выбор (1-4): ", 1, 4);
}

int menu_choose_level(int count) {
    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Уровень 1-%d (0 - назад): ", count);
    return read_int(prompt, 0, count);
}

void menu_show_records(const Record rec[], int count) {
    clear_screen();
    hline("╔", "╗");
    printf("║           РЕКОРДЫ            ║\n");
    hline("╚", "╝");
    if (count == 0) {
        printf("Пока нет ни одного рекорда\n");
        return;
    }
    for (int i = 0; i < count; i++)
        printf("%2d. %-*s уровень %d  очки %d\n",
               i + 1, NAME_LEN, rec[i].name, rec[i].level, rec[i].score);
}