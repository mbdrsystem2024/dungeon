#include "save.h"

int write_save(const char *file_name, int current_room){
    Save_struct save_data;

    memcpy(save_data.rooms, rooms, sizeof(rooms));

    save_data.hero = hero;
    save_data.current_room = current_room;
    save_data.enemies_count = enemies_len(enemies_list);
    save_data.treasures_count = treasures_len(treasures_list);
    save_data.inventory_count = inventory_count;


    FILE *file = fopen(file_name, "wb");

    if (!file){
        return 0;
    }

    uint32_t hash = control_key;

    hash = calculate_hash_code(&save_data, sizeof(Save_struct), hash);

    fwrite(&save_data, sizeof(Save_struct), 1, file);
    

    // смертельный номер, запись списков в файл
    Enemy_node *current_enemy_node = enemies_list;
    while(current_enemy_node != NULL){
        fwrite(&(current_enemy_node->id), sizeof(int), 1, file);
        fwrite(&(current_enemy_node->data), sizeof(EnemyDef), 1, file);

        hash = calculate_hash_code(&(current_enemy_node->id), sizeof(int), hash);
        hash = calculate_hash_code(&(current_enemy_node->data), sizeof(EnemyDef), hash);
        

        current_enemy_node = current_enemy_node->next;
    }


    Treasure_node *current_treasure_node = treasures_list;
    while(current_treasure_node != NULL){
        fwrite(&(current_treasure_node->id), sizeof(int), 1, file);
        fwrite(&(current_treasure_node->data), sizeof(TreasureDef), 1, file);

        hash = calculate_hash_code(&(current_treasure_node->id), sizeof(int), hash);
        hash = calculate_hash_code(&(current_treasure_node->data), sizeof(TreasureDef), hash);
        
        current_treasure_node = current_treasure_node -> next;
    }

    for (int i = 0; i < inventory_count; i++){
        fwrite(&inventory[i], sizeof(int), 1, file);
        hash = calculate_hash_code(&inventory[i], sizeof(int), hash);
    }
    
    
    fwrite(&hash, sizeof(uint32_t),1, file);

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

    Enemy_node *enemies_buff_list = NULL;
    EnemyDef enemies_buff_data = {0};

    Treasure_node *treasures_buff_list = NULL;
    TreasureDef treasures_buff_data = {0};




    uint32_t expected_hash = control_key;
    // собираем требуемый hash код 


    if (fread(&data_buff, sizeof(Save_struct), 1, file)!=1){
        fclose(file);
        return -1;
    }

    if (data_buff.enemies_count < 0 || (data_buff.treasures_count < 0)){
        fclose(file);
        printf("файл сохранений явно поврежден, счетчики некорректны");
        Sleep(1000);
        return -1;
    }
    if (data_buff.enemies_count > 1000 || (data_buff.treasures_count > 1000)){
        fclose(file);
        printf("файл сохранений явно поврежден, счетчики некорректны");
        Sleep(1000);
        return -1;
    }
    if (data_buff.inventory_count > 100 || (data_buff.inventory_count < 0)){
        fclose(file);
        printf("файл сохранений явно поврежден, счетчики некорректны");
        Sleep(1000);
        return -1;
    }
    int *inventory_buff = NULL;
    inventory_buff = malloc(sizeof(int)*data_buff.inventory_count);

    if (inventory_buff == NULL && data_buff.inventory_count != 0){
        fclose(file);
        printf("не удалось выделить память");
        Sleep(1000);
        return -1;
    }


    for (int i = 0; i < NUM_ROOMS; i++){
        if (data_buff.rooms[i].treasure_count < 0 || data_buff.rooms[i].treasure_count > MAX_ROOM_TREASURES){
            free(inventory_buff);
            fclose(file);
            return -1;
        }
    }

    // накопительный счетчик  прочтения
    expected_hash = calculate_hash_code(&data_buff,sizeof(Save_struct), expected_hash);

    

    for (int i = 0; i < (data_buff.enemies_count); i++){
        int enemy_id;
        if (fread(&enemy_id,sizeof(int), 1, file)!=1){
            terminate_enemies_list(&enemies_buff_list);
            free(inventory_buff);
            fclose(file);
            return -1;
        }
        if (fread(&enemies_buff_data, sizeof(EnemyDef), 1, file)!=1){
            terminate_enemies_list(&enemies_buff_list);
            free(inventory_buff);
            fclose(file);
            return -1;
        }

        expected_hash = calculate_hash_code(&enemy_id, sizeof(int), expected_hash);
        expected_hash = calculate_hash_code(&enemies_buff_data, sizeof(EnemyDef), expected_hash);

        if (enemy_append(&enemies_buff_list, enemy_id, enemies_buff_data)!=1){
            terminate_enemies_list(&enemies_buff_list);
            terminate_treasures_list(&treasures_buff_list);
            free(inventory_buff);
            fclose(file);
            printf("память не выделилась");
            Sleep(1000);
            return -1;
        }
    }

    for (int i = 0; i < (data_buff.treasures_count); i++){
        int treasure_id;


        if (fread(&treasure_id,sizeof(int), 1, file)!=1){
            terminate_enemies_list(&enemies_buff_list);
            terminate_treasures_list(&treasures_buff_list);
            free(inventory_buff);
            fclose(file);
            return -1;
        }
        if (fread(&treasures_buff_data, sizeof(TreasureDef), 1, file)!=1){
            terminate_enemies_list(&enemies_buff_list);
            terminate_treasures_list(&treasures_buff_list);
            free(inventory_buff);
            fclose(file);
            return -1;
        }

        expected_hash = calculate_hash_code(&treasure_id, sizeof(int), expected_hash);
        expected_hash = calculate_hash_code(&treasures_buff_data, sizeof(TreasureDef), expected_hash);

        

        if (treasure_append(&treasures_buff_list, treasure_id, treasures_buff_data)!=1){
            terminate_enemies_list(&enemies_buff_list);
            terminate_treasures_list(&treasures_buff_list);
            free(inventory_buff);
            fclose(file);

            printf("память не выделилась");
            Sleep(1000);
            return -1;
        }
    }

    for (int i = 0; i < data_buff.inventory_count; i++){
        if (fread(&inventory_buff[i], sizeof(int), 1, file) != 1){
            terminate_enemies_list(&enemies_buff_list);
            terminate_treasures_list(&treasures_buff_list);
            free(inventory_buff);
            fclose(file);
            return -1;
        }

        expected_hash = calculate_hash_code(
            &inventory_buff[i], sizeof(int), expected_hash);
    }
    


    uint32_t file_hash;
    if (fread(&file_hash, sizeof(uint32_t), 1, file)!=1){
        terminate_enemies_list(&enemies_buff_list);
        terminate_treasures_list(&treasures_buff_list);
        free(inventory_buff);
        fclose(file);
        return -1;
    }
    

    if (file_hash!=expected_hash){
        printf("file changed or damaged \n");
        terminate_enemies_list(&enemies_buff_list);
        terminate_treasures_list(&treasures_buff_list);
        free(inventory_buff);

        fclose(file);
        Sleep(1000);
        return -1;
    }

    

    out_data = data_buff;

    // printf("pamparams");
    // printf("%d %d \n", out_data.hero.hero_coords[0], out_data.hero.hero_coords[0]);
    // printf("%d \n", out_data.current_room);
    // Sleep(5000);
    

    memcpy(rooms, out_data.rooms, sizeof(rooms));
    hero = out_data.hero;
    current_room = out_data.current_room;
    inventory_count = out_data.inventory_count;


    terminate_enemies_list(&enemies_list);
    terminate_treasures_list(&treasures_list);
    free(inventory);


    enemies_list = enemies_buff_list;
    treasures_list = treasures_buff_list;
    inventory = inventory_buff;

    int failed = ferror(file);

    if (fclose(file) != 0) {
        failed = 1;
    }
    if (failed == 1){
        return -1;
    }

    return current_room;
}

uint32_t calculate_hash_code(const void *data, size_t size, uint32_t hash){
    // функция подсчета хэш кода
    // используется для подсчета хэш функции для записи и проверки
    // сохранения 
    const uint8_t *bytes = (const uint8_t *)data;

    for (size_t i = 0; i < size; i++){
        hash = hash * 33 + (bytes[i] ^ 0xAA);
    }

    return hash;
}


