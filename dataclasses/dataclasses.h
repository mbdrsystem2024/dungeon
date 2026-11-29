#ifndef DATACLASSES_H
#define DATACLASSES_H

#include <stdio.h>


#define ROOM_HEIGHT (10)
#define ROOM_WIDTH (15)

#define NUM_ROOMS (15)
#define NUM_ENEMIES (1)
#define NUM_TREASURES (1)




typedef struct{
    int height[2];
    int width[2];
}  Door_sills;

typedef struct{// структура отвечающая за данные отдельной комнаты
    short int room_id;
    int outputs[4];
    int enemy_id;
    int capacity_id;
} RoomDef;

typedef struct{// структура отвечающая за даннные отдельного врага
    short int enemy_id;
    short int level;
    short int health;
    short int power;
} EnemyDef;

typedef struct{// структура отвечающая за данные отдельного сокровища
    short int treasure_id;
    short int power;
    short int health;
    short int weight;
} TreasureDef;


typedef struct {// структура отвечающая за данные герои
    short int level;
    short int power;

    short int health;
    short int curret_health;

    short int capacity;
    short int curret_capacity;

    int hero_coords[2];
} Hero;

typedef struct{ // структура использующаяся в сохранениии данных
    RoomDef rooms[NUM_ROOMS];
    EnemyDef enemies[NUM_ENEMIES];
    TreasureDef treasures[NUM_TREASURES];
    Hero hero;
    int current_room;
} Save_struct;




extern RoomDef rooms[NUM_ROOMS];
extern EnemyDef enemies[NUM_ENEMIES];
extern Hero hero;
extern TreasureDef treasures[NUM_TREASURES];
extern int current_room;
extern Door_sills door_sills;


void generate_door_idx(void);


#endif 