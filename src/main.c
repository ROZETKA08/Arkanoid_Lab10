#include <stdio.h>
#include "types.h"
#include "menu.h"
#include <time.h>
#include <stdlib.h>

int main(void) {
    srand((unsigned)time(NULL));
    /* Заглушки: заменим вызовами модулей, когда они появятся */
    Record demo[2] = { {"Ivan", 2, 340}, {"Anna", 1, 120} };
    int level_count = 3;

    int run = 1;
    while (run) {
        int choice = menu_main();

        switch (choice) {
        case 1:
            printf("\n[заглушка] здесь будет запуск игры с уровня 1\n");
            wait_enter();
            break;
        case 2: {
            int level = menu_choose_level(level_count);
            if (level > 0)
                printf("\n[заглушка] здесь будет запуск уровня %d\n", level);
            if (level != -1)
                wait_enter();
            break;
        }
        case 3:
            menu_show_records(demo, 2);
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