#ifndef DATACLASSES_H
#define DATACLASSES_H

#include <stdio.h>
#include <string.h>
#include <windows.h> 


#define ROOM_HEIGHT (10)
#define ROOM_WIDTH (15)

#define NUM_ROOMS (15)
#define NUM_ENEMIES (2)
#define NUM_TREASURES (1)


#define MAX_ROOM_TREASURES 16



typedef struct Door_sills{
    int height[2];
    int width[2];
} Door_sills;
 
typedef struct RoomDef{// структура отвечающая за данные отдельной комнаты
    short int room_id;
    int outputs[4];
    int enemy_id;
    int treasure_ids[MAX_ROOM_TREASURES];
    int treasure_count;
} RoomDef;

typedef struct EnemyDef{// структура отвечающая за даннные отдельного врага
    short int level;
    short int health;
    short int power;
} EnemyDef;

typedef struct TreasureDef{// структура отвечающая за данные отдельного сокровища
    char name[64];
    short int power;
    short int health;
    short int weight;
    short int capacity_bonus;
} TreasureDef;



// Структуры реализации списков для храненения данных сокровищ и монстров 
typedef struct Enemy_node{
    int id;
    EnemyDef data;
    struct Enemy_node *next;
} Enemy_node;

typedef struct Treasure_node{
    int id;
    TreasureDef data;
    struct Treasure_node *next;
} Treasure_node;

typedef struct Lists_heads{
    Enemy_node enemies_list;
    Treasure_node treasures_list;
} Lists_heads;

typedef struct Final_boss{
    int health;
    int power;
} Final_boss;



typedef struct {// структура отвечающая за данные герои
    short int level;
    short int power;

    short int health;
    short int curret_health;

    short int capacity;
    short int curret_capacity;

    int experience;

    int hero_coords[2];
} Hero;



typedef struct{ // структура использующаяся в сохранениии данных
    RoomDef rooms[NUM_ROOMS];
    Hero hero;
    int current_room;
    short int enemies_count;
    short int treasures_count;
    int inventory_count;
} Save_struct;




extern RoomDef rooms[NUM_ROOMS];
extern EnemyDef enemies[NUM_ENEMIES];
extern Hero hero;
extern TreasureDef treasures[NUM_TREASURES];
extern int current_room;
extern Door_sills door_sills;
extern Enemy_node *enemies_list;
extern Treasure_node *treasures_list;
extern Final_boss final_boss;
extern int *inventory;
extern int inventory_count;


void generate_door_idx(void);
int init_game(void);
TreasureDef treasure_gen(int level);
int generate_objects(void);

#endif 
