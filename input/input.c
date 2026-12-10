#include <conio.h>
#include <windows.h>



#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_ESC 27


void process_input(int *x, int *y, int *is_esc) {
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        *is_esc = 1;
    }
    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) {
        (*y)--;
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) {
        (*y)++;
    }
    if (GetAsyncKeyState(VK_LEFT) & 0x8000 || GetAsyncKeyState('A') & 0x8000) {
        (*x)--;
    }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000 || GetAsyncKeyState('D') & 0x8000) {
        (*x)++;
    }
}


int process_menu(int *curret_choice_idx, int points_num){
    int is_choice_made = 0;
    points_num = points_num - 1;
    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) {
        (*curret_choice_idx)--;
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) {
        (*curret_choice_idx)++;
    }
    if (GetAsyncKeyState(VK_RETURN) & 0x8000){
        is_choice_made = 1;
    }
    if (*curret_choice_idx < 0){
        *curret_choice_idx = 0;
    }
    if (*curret_choice_idx > points_num){
        *curret_choice_idx = points_num;
    }
    Sleep(100);
    return is_choice_made;
}


int process_level_up(int *curret_choice_idx, int points_num, int *is_esc, int *enter_down){
    int is_choice_made = 0;
    points_num = points_num - 1;

    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        *is_esc = 1;
    }
    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) {
        (*curret_choice_idx)--;
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) {
        (*curret_choice_idx)++;
    }
    int enter_pressed = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
    if (enter_pressed && !*enter_down){
        is_choice_made = 1;
    }
    *enter_down = enter_pressed;
    if (*curret_choice_idx < 0){
        *curret_choice_idx = 0;
    }
    if (*curret_choice_idx > points_num){
        *curret_choice_idx = points_num;
    }
    Sleep(100);
    return is_choice_made;
}


int process_inventory(int *curret_choice_idx, int points_num, int *is_esc, int *previous_keys){
    points_num = points_num - 1;
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        *is_esc = 1;
    }

    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) {
        (*curret_choice_idx)--;
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) {
        (*curret_choice_idx)++;
    }


    if (*curret_choice_idx < 0){
        *curret_choice_idx = 0;
    }
    if (points_num < 0){
        points_num = 0;
    }
    if (*curret_choice_idx > points_num){
        *curret_choice_idx = points_num;
    } 
    int keys = 0;
    if (GetAsyncKeyState('A') & 0x8000) keys |= 1;
    if (GetAsyncKeyState('D') & 0x8000) keys |= 2;
    int pressed = keys & ~*previous_keys;
    *previous_keys = keys;
    if (pressed & 1) {
        return 1;
    }

    if (pressed & 2) {
        return -1;
    }

    return 0;
}


int process_combat(void){
    int is_move_made = 0;

    if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
        is_move_made = 1;
    }

    Sleep(100);

    return is_move_made;

}
