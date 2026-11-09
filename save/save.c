#include "save.h"

int write_save(const char *file_name, int current_room){
    Save_struct save_data;

    memcpy(save_data.rooms, rooms, sizeof(rooms));
    memcpy(save_data.enemies, enemies, sizeof(enemies));
    memcpy(save_data.treasures, treasures, sizeof(treasures));

    save_data.hero = hero;
    save_data.current_room = current_room;

    FILE *file = fopen(file_name, "wb");

    if (!file){
        return 0;
    }

    uint32_t check_sum = calculate_hash_code(&save_data, sizeof(Save_struct));

    fwrite(&save_data, sizeof(Save_struct), 1, file);
    fwrite(&check_sum, sizeof(uint32_t), 1, file);

    fclose(file);
    return 1;
}

int load_save(const char *filename){
    Save_struct out_data;
    FILE *file = fopen(filename, "rb");
    if (!file){
        printf("something in load got wrong \n");
        Sleep(1000);
        return -1;
    }
    Save_struct data_buff;
    uint32_t file_hash;

    size_t read_data = fread(&data_buff, sizeof(Save_struct), 1, file);
    size_t read_hash = fread(&file_hash, sizeof(uint32_t), 1, file);

    if(read_data != 1 || read_hash !=1 ){
        printf("something in load got wrong \n");
        Sleep(1000);
        return -1;
    }
    
    uint32_t expected_hash= calculate_hash_code(&data_buff, sizeof(Save_struct));

    if (file_hash!=expected_hash){
        printf("file changed or damaged \n");
        Sleep(1000);
        return -1;
    }
    out_data = data_buff;

    printf("pamparams");
    printf("%d %d \n", out_data.hero.hero_coords[0], out_data.hero.hero_coords[0]);
    printf("%d %d \n", out_data.current_room);
    Sleep(5000);
    

    memcpy(rooms, out_data.rooms, sizeof(rooms));
    memcpy(enemies, out_data.enemies, sizeof(enemies));
    memcpy(treasures, out_data.treasures, sizeof(treasures));

    hero = out_data.hero;
    current_room = out_data.current_room;


    return current_room;
}

uint32_t calculate_hash_code(const void *data, size_t size){
    // функция подсчета хэш кода
    // используется для подсчета хэш функции для записи и проверки
    // сохранения 
    const uint8_t *bytes = (const uint8_t *)data;
    uint32_t hash = control_key;

    for (size_t i = 0; i < size; i++){
        hash = hash * 33 + (bytes[i] ^ 0xAA);
    }

    return hash;
}


