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

const char *status_text(Status s) {
    switch (s) {
    case OK:         return "ошибок нет";
    case ERR_OPEN:   return "не удалось открыть файл";
    case ERR_EMPTY:  return "файл пустой или в нём нет нужных данных";
    case ERR_FORMAT: return "битая строка: неверное число полей или буквы вместо чисел";
    case ERR_NUMBER: return "число вне допустимого диапазона или кирпич не помещается в поле";
    }
    return "неизвестная ошибка";
}

void read_name(const char *prompt, char *out, size_t size)
{
    char line[128];
    size_t n = 0;

    if (out == NULL || size < 8) {
        return;
    }
    out[0] = '\0';

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) != NULL) {
        const unsigned char *p = (const unsigned char *)line;

        while (*p == ' ' || *p == '\t') {
            ++p;                                    // пробелы в начале не нужны
        }
        while (*p != '\0' && *p != '\n') {
            unsigned char c = *p;
            if (c < 32 || c == 127 || (c >= 0x80 && c < 0xC0)) {
                ++p;                                // управляющие и «одинокие» байты пропускаем
                continue;
            }
            if (c == ' ' || c == '\t') {
                c = '_';                            // в файле имя - одно слово
            }

            size_t len = 1;
            if (c >= 0xF0)      len = 4;
            else if (c >= 0xE0) len = 3;
            else if (c >= 0xC0) len = 2;

            int ok = 1;
            for (size_t k = 1; k < len; ++k) {
                if ((p[k] & 0xC0) != 0x80) {
                    ok = 0;
                }
            }
            if (!ok) {
                ++p;
                continue;
            }
            if (n + len > size - 1) {
                break;                              // не влезает: не режем символ пополам
            }
            if (len == 1) {
                out[n++] = (char)c;
                ++p;
            } else {
                memcpy(out + n, p, len);
                n += len;
                p += len;
            }
        }
    }

    while (n > 0 && out[n - 1] == '_') {
        --n;                                        // хвостовые пробелы
    }
    out[n] = '\0';
    if (n == 0) {
        strcpy(out, "Player");
    }
}