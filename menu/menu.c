#include "menu.h"

int play_menu(void){
    int curret_choice_idx = 0;
    int is_choice_made = 0;

    while (is_choice_made == 0){
        is_choice_made = process_menu(&curret_choice_idx, 4);
        draw_menu(curret_choice_idx);
    }
    
    return curret_choice_idx;
}

int play_pause_menu(void){
    int curret_choice_idx = 0;
    int is_choise_made = 0;

    while (is_choise_made == 0){
        is_choise_made = process_menu(&curret_choice_idx, 4);
        draw_pause_menu(curret_choice_idx);
    }
    return curret_choice_idx;
}
