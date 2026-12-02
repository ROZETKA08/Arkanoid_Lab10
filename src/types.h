#ifndef TYPES_H
#define TYPES_H

//Размеры и лимиты 
#define FIELD_W      40      // ширина поля в символах
#define FIELD_H      24      // высота поля в строках
#define BRICK_W      4       // ширина одного кирпича в символах
#define MAX_BRICKS   200     // максимум кирпичей на уровне
#define MAX_BONUSES  8       // сколько бонусов может падать одновременно
#define MAX_LEVELS   10      // максимум уровней в levels.txt
#define MAX_RECORDS  10      // сколько рекордов храним
#define NAME_LEN     16      // длина имени игрока в рекордах

//Статус операций (для проверок входных данных)
typedef enum {
    OK = 0,
    ERR_OPEN,        
    ERR_EMPTY,       
    ERR_FORMAT,      
    ERR_NUMBER       
} Status;

//Бонусы
typedef enum {
    BONUS_NONE = 0,
    BONUS_WIDE,      
    BONUS_LIFE,    
    BONUS_SLOW      
} BonusType;

// Кирпич 
typedef struct {
    int x, y;        
    int alive;          
    BonusType bonus;   
} Brick;

// Падающий бонус 
typedef struct {
    int x, y;
    int active;          
    BonusType type;
} Bonus;

// Мяч 
typedef struct {
    double x, y;       
    double dx, dy;      
    int speed;          
    int bounces;       
} Ball;

// Платформа 
typedef struct {
    int x;               
    int y;           
    int width;         
} Paddle;

// Запись в таблице рекордов
typedef struct {
    char name[NAME_LEN];
    int level;
    int score;
} Record;

// Всё состояние игры в одной структуре 
typedef struct {
    Brick  bricks[MAX_BRICKS];
    int    brick_count;     
    int    bricks_alive;    
    Bonus  bonuses[MAX_BONUSES];
    Ball   ball;
    Paddle paddle;
    int    level;
    int    lives;
    int    score;
} Game;

#endif