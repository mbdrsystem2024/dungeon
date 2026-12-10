#include "dungeon.h"
#include "../hero/hero.h"



int play_dungeon(void){
    int is_running = 1;
    int is_esc = 0;
    int door;
    int pause_menu_choice = 0;
    int inventory_key_down = 0;
    int on_treasure = 0;

    while (is_running){ // цикл игра
        // printf("1");
        process_input(&hero.hero_coords[0], &hero.hero_coords[1], &is_esc); 
        //передаем ссылки, функция читает клавиши и редактирует переменные по ссылкам
        
        door = valid_input_data(&hero.hero_coords[0], &hero.hero_coords[1], rooms[current_room].outputs);
        
        if (door!=-1 && rooms[current_room].outputs[door]!= 0){
            current_room = rooms[current_room].outputs[door];
        }

        // выпускаем финального босса если зашли в 14 комнату
        if (current_room == 14){
            int result = play_final_combat();

            if (result == 1){
                printf("WIN");
                Sleep(10000);
            }
            else {
                return -1; // проигрыш или ошибка
            }
        }
        else if (rooms[current_room].enemy_id != 0){
            int result = play_combat(rooms[current_room].enemy_id);

            if (result == 1) {
                rooms[current_room].enemy_id = 0;
            }
            else {
                return -1; // проигрыш или ошибка
            }
        }

        // printf("%d     %d",hero_coords_x, hero_coords_y);
        if (is_esc){
            is_running = 0;
        }

        int inventory_key = (GetAsyncKeyState('E') & 0x8000) != 0;
        int at_treasure = hero.hero_coords[0] == ROOM_WIDTH / 2 &&
            hero.hero_coords[1] == ROOM_HEIGHT / 2;
        if (!is_esc && ((inventory_key && !inventory_key_down) ||
            (at_treasure && !on_treasure && rooms[current_room].treasure_count > 0))){
            play_inventory();
            inventory_key = (GetAsyncKeyState('E') & 0x8000) != 0;
        }

        inventory_key_down = inventory_key;
        on_treasure = at_treasure;

        int treasures_coords[2] = {-1, -1};

        if (rooms[current_room].treasure_count > 0) {
            treasures_coords[0] = ROOM_WIDTH / 2;
            treasures_coords[1] = ROOM_HEIGHT / 2;
        }

        render_input_def render_input = { // рендерим  сцену
            {hero.hero_coords[0], hero.hero_coords[1]}, // hero_coords
            {-1, -1},                       // monster_coords они пока не использует но пусть будут
            {treasures_coords[0], treasures_coords[1]},                       // treasure_coords
            {
            rooms[current_room].outputs[0],
            rooms[current_room].outputs[1],
            rooms[current_room].outputs[2],
            rooms[current_room].outputs[3]
            }                 // quits_data
        };
        
        render_room(render_input);
        // printf("1");
        Sleep(120);
    }

    // вызов меню паузы и обработка
    if (is_esc == 1){
        is_esc = 0;
        while (is_esc == 0){
            pause_menu_choice = play_pause_menu();
            Sleep(80);
            if (pause_menu_choice == 0){
                is_esc = 1;
                play_dungeon();
            }
            if (pause_menu_choice == 1){
                write_save("saves/save_1.bin", current_room);
            }
            if (pause_menu_choice == 2){
                is_esc = 1;
                current_room = load_save("saves/save_1.bin");
                if (current_room != -1){
                    play_dungeon();
                }
                else{
                    printf("load save error");
                    Sleep(5000);
                    current_room = 1;
                }
            }
            if (pause_menu_choice == 3){
                is_esc = 1;
                return 1;
            }
        }
    }
    return 1;
}
