#include "dataclasses.h"

#include "../enemies/enemies.h"
#include "../treasures/treasures.h"

Door_sills door_sills;
int current_room;

/*
первое число - id команты для читабельности

массив - список комнат в которые есть двери
нумеруется по часовой стреке начиная с нижней комнаты
то есть {0,2,3,4} - означает что нижней двери нет, левая открывается в команту с id 2
вверх - в комнату 3, и наконец вправо - в комнату 4

потом - id монстра, ноль если его нет
потом - массив id сокровищ и количество сокровищ в комнате
*/

// Номера растут по расстоянию от старта: 1; 2-5; 6-12; 13-14.
RoomDef rooms_template[] = {
    {0,{0,0,0,0}, 0, {0}, 0}, // команата - заглушка
    {1,{4,5,2,3}, 0, {0}, 0},
    {2,{1,6,7,8}, 0, {0}, 0},
    {3,{0,1,0,9}, 0, {0}, 0},
    {4,{10,11,1,0}, 0, {0}, 0},
    {5,{0,12,0,1}, 0, {0}, 0},
    {6,{0,0,0,2}, 0, {0}, 0},
    {7,{2,0,0,0}, 0, {0}, 0},
    {8,{0,2,0,0}, 0, {0}, 0},
    {9,{0,3,13,0}, 0, {0}, 0},
    {10,{0,0,4,0}, 0, {0}, 0},
    {11,{14,0,0,4}, 0, {0}, 0},
    {12,{0,0,0,5}, 0, {0}, 0},
    {13,{9,0,0,0}, 0, {0}, 0},
    {14,{0,0,11,0}, 0, {0}, 0},
};

Hero hero = {1,1, 10,10, 8,0, 0, {0,0}};

Final_boss final_boss = {
    .health = 100,
    .power = 100,
};


Enemy_node *enemies_list = NULL;
Treasure_node *treasures_list = NULL;

RoomDef rooms[NUM_ROOMS];

int *inventory = NULL; 
int inventory_count = 0;
 


void generate_door_idx(void){
    door_sills = (Door_sills){
        .height = {
            ROOM_HEIGHT / 3,
            ROOM_HEIGHT - ROOM_HEIGHT / 3
        },
        .width = {
            ROOM_WIDTH / 3,
            ROOM_WIDTH - ROOM_WIDTH / 3
        }
    };
    // printf("%d", (i > ROOM_HEIGHT / 3 - 1) && (i < ROOM_HEIGHT - ROOM_HEIGHT / 3));
    // printf("\n");
    // printf("%d", ((i > ROOM_WIDTH / 3 -1) && (i < ROOM_WIDTH - ROOM_WIDTH / 3)));
    // printf("\n");
}


int init_game(void){
    terminate_enemies_list(&enemies_list);
    terminate_treasures_list(&treasures_list);

    hero = (Hero){1,3, 1000,1000, 8,0, 0, {0,0}};

    free(inventory);
    inventory = NULL;
    inventory_count = 0;

    memcpy(rooms, rooms_template, sizeof rooms); // копируем комнаты из шаблона

    current_room = 1;


    // дальше - заполнение врагами и скоровищами
    if (generate_objects() == -1){
        printf("сгенерировать врагов и сокровища не удалось");
        Sleep(1000);
        return -1; 
    }


    return 1;
}


int generate_objects(void){
    short int num_enemies = 5;
    short int bonus_treasures = 4;

    short int treasures_idx_counter = 1;

    short int availiable_for_enemy_rooms[NUM_ROOMS] = {0,0,1,1,1,1,1,1,1,1,1,1,1,1,0};
    short int sum_av_rooms_enemies = 12;
    short int availiable_for_treasures_rooms[NUM_ROOMS] = {0,0,1,1,1,1,1,1,1,1,1,1,1,1,0};
    short int sum_av_rooms_treasures = 12;





    for (short int enemy_idx = 1; enemy_idx < num_enemies+1; enemy_idx++){

        int value = rand() % sum_av_rooms_enemies;

        int counter = 0;
        for (int i = 0; i < NUM_ROOMS; i++){
            if (counter == value && availiable_for_enemy_rooms[i]==1){
                EnemyDef enemy;
                int level = (i + 3) / 3;// + (rand() % 3 - 1);
                enemy.level = max(level, 1);
                //зависимость от расстояния и случайности +- 1

                enemy.health = 10 + (enemy.level - 1) * 8;
                enemy.power = enemy.level;

                if (enemy_append(&enemies_list, enemy_idx, enemy)==-1){
                    printf("ошибка выделения памяти; этап: генерация противников");
                    Sleep(1000);
                    return -1;
                }


                if (rand() % 100 < 80) {
                    // с 80% шансом даем дрроп с монстра, 
                    // потом еще фиксированное количество бонусных сокровищ раскидывается по карте
                    TreasureDef treasure;
                    treasure = treasure_gen(enemy.level);
                    if (treasure_append(&treasures_list, treasures_idx_counter, treasure)==-1){
                        printf("ошибка выделения памяти;  этап - генерация награды за противников");
                        Sleep(1000);
                        return -1;
                    }
                    rooms[i].treasure_ids[rooms[i].treasure_count] = treasures_idx_counter;
                    rooms[i].treasure_count++;
                    treasures_idx_counter ++;
                    availiable_for_treasures_rooms[i] = 0;
                    sum_av_rooms_treasures--;

                }

                rooms[i].enemy_id = enemy_idx;
                availiable_for_enemy_rooms[i] = 0;
                sum_av_rooms_enemies --;
                break;
            }
            if (availiable_for_enemy_rooms[i]==1){
                counter++;
            }
        }   
    }

    for (short int treasure_idx = 1; treasure_idx < bonus_treasures+1; treasure_idx++){

        int value = rand() % sum_av_rooms_treasures;

        int counter = 0;
        for (int i = 0; i < NUM_ROOMS; i++){
            if (counter == value && availiable_for_treasures_rooms[i]==1){
                int level = (i + 3) / 3 + (rand() % 3 - 1);
                level = max(level, 1);
                TreasureDef treasure = treasure_gen(level);
                
                if (treasure_append(&treasures_list, treasures_idx_counter+treasure_idx, treasure)==-1){
                        printf("ошибка выделения памяти;  этап - генерация награды за противников");
                        Sleep(1000);
                        return -1;
                    }
                rooms[i].treasure_ids[rooms[i].treasure_count] = treasures_idx_counter+treasure_idx;
                rooms[i].treasure_count++;
                availiable_for_treasures_rooms[i] = 0;
                sum_av_rooms_treasures--;
                break;
            }
            if (availiable_for_treasures_rooms[i]==1){
                counter++;
            }
        }
    }


    return 1;
}



TreasureDef treasure_gen(int level){
    TreasureDef treasure = {0};

    switch (rand()%4){
        case 0:
            strcpy(treasure.name, "sword");
            treasure.power = level + (rand()%3 - 1);
            treasure.power = max(treasure.power, 1);
            treasure.weight = level;
            break;
        case 1:
            strcpy(treasure.name, "armor");
            treasure.health = level + (rand()%3 - 1);
            treasure.health = max(treasure.health, 1);
            treasure.weight = level;
            break;
        case 2:
            strcpy(treasure.name, "backpack");
            treasure.capacity_bonus = level + (rand()%3 - 1);
            treasure.capacity_bonus = max(treasure.capacity_bonus, 1);
            break;
        case 3:
            strcpy(treasure.name, "amulet");
            treasure.health = max(level - 1,1);
            treasure.power = max(level - 1,1);
            treasure.power = max(treasure.power, 1);
            treasure.health = max(treasure.health, 1);
            treasure.weight = 1;
            break;
    }
    return treasure;
}
