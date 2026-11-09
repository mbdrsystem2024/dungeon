#include "dataclasses.h"
int door_height_idxs[ROOM_HEIGHT];
int door_width_idxs[ROOM_WIDTH];
int current_room;

/*
первое число - id команты для читабельности

массив - список комнат в которые есть двери
нумеруется по часовой стреке начиная с нижней комнаты
то есть {0,2,3,4} - означает что нижней двери нет, левая открывается в команту с id 2
вверх - в комнату 3, и наконец вправо - в комнату 4

потом - id монстра, ноль если его нет
потом - id сокровища, ноль если его там нет
*/

RoomDef rooms[] = {
    {0,{0,0,0,0}, 0, 0}, // команата - заглушка
    {1,{9,13,2,6}, 0, 0},
    {2,{1,3,4,5}, 0, 0},
    {3,{0,0,0,2}, 0, 0},
    {4,{2,0,0,0}, 0, 0},
    {5,{0,2,0,0}, 0, 0},
    {6,{0,1,0,7}, 0, 0},
    {7,{0,6,8,0}, 0, 0},
    {8,{7,0,0,0}, 0, 0},
    {9,{10,11,1,0}, 0, 0},
    {10,{0,0,9,0}, 0, 0},
    {11,{12,0,0,9}, 0, 0},
    {12,{0,0,11,0}, 0, 0},
    {13,{0,14,0,1}, 0, 0},
    {14,{0,0,0,13}, 0, 0},
};

Hero hero = {0,0, 0,0, 0,0, {0,0}};



EnemyDef enemies[] = {
    {0,0,0}, // враг заглушка 
};
TreasureDef treasures[] = {
    {0,0,0,0} //сокровище заглушка
};



void generate_door_idx(void){
    for (int i = 0; i < ROOM_HEIGHT; i++){
        if ((i > ROOM_HEIGHT / 3 - 1) && (i < ROOM_HEIGHT - ROOM_HEIGHT / 3)){
            door_height_idxs[i] = 1;
        }
        // printf("%d", (i > ROOM_HEIGHT / 3 - 1) && (i < ROOM_HEIGHT - ROOM_HEIGHT / 3));
    }
    // printf("\n");
    for (int i = 0; i < ROOM_WIDTH; i++){
        if ((i > ROOM_WIDTH / 3 - 1) && (i < ROOM_WIDTH - ROOM_WIDTH / 3)){
            door_width_idxs[i] = 1;
        }
        // printf("%d", ((i > ROOM_WIDTH / 3 -1) && (i < ROOM_WIDTH - ROOM_WIDTH / 3)));
    }
    // printf("\n");

}