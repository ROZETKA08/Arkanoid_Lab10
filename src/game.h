#ifndef GAME_H
#define GAME_H
 
#define LEVELS_FILE "levels.txt"
 
/* Играет подряд уровни first_level..level_count.
   Возвращает набранные очки, а в *reached_level кладёт последний достигнутый
   уровень (reached_level можно передать NULL). Нужен настоящий терминал. */
int game_run(int first_level, int level_count, int *reached_level);
 
#endif
 