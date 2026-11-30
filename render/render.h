#ifndef RENDER_H
#define RENDER_H
#include <windows.h>
#include "../dataclasses/dataclasses.h"

// указывается все, -1 в координатах если такого в комнате нет
typedef struct{
    int hero_coords[2];
    int monster_coords[2];
    int treasure_coords[2];
    int quits_data[4];
} render_input_def;

void clear_buffer(WORD attributes);
void draw_char(int x, int y, char ch, WORD color);
void draw_string(int x, int y, const char* str, WORD color);
void render_buffer(HANDLE hConsole);
void draw_room(int quits[4], WORD color_wall, WORD color_door);
void render_room(render_input_def coords);
void init_console(void);
void draw_menu(int curret_choice_idx);
void draw_pause_menu(int curret_choice_idx);
void render_combat(short int die_value, short int total_moster_health, short int current_mosdter_health);


#endif 