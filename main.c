#include "main.h"



int main() {
    
    // стартуем с 0

    int menu_choice;
    srand((unsigned int)time(NULL)); // генератор для кубика


    generate_door_idx(); // генерим структуру для границ дверей.
    init_console(); // инициализируем меню
    menu_choice = play_menu();

    while (menu_choice != 3){
        menu_choice = play_menu();
        if (menu_choice == 0){
            if (init_game() == 1) {
                play_dungeon();
            }
    
        }
        if (menu_choice == 1){
            current_room = load_save("saves/save_1.bin");
            if (current_room != -1){
                play_dungeon();
            }
            else{
                printf("load save error");
                Sleep(1000);
                current_room = 1;
            }
        }
        if (menu_choice == 2){
            printf("aboba");
        }
    }
   



}