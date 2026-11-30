#include "render.h"

#define SCREEN_WIDTH 60
#define SCREEN_HEIGHT 20


HANDLE hConsole;

CHAR_INFO screenBuffer[SCREEN_WIDTH * SCREEN_HEIGHT];

void init_console(void){
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE); 
    CONSOLE_CURSOR_INFO cursorInfo = {1, FALSE};
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// очистка экрана
void clear_buffer(WORD attributes) {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        screenBuffer[i].Char.AsciiChar = ' ';
        screenBuffer[i].Attributes = attributes;
    }
}

// рисуем отдельный символ
void draw_char(int x, int y, char ch, WORD color) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
    int index = y * SCREEN_WIDTH + x;
    screenBuffer[index].Char.AsciiChar = ch;
    screenBuffer[index].Attributes = color;
}

// рисуем строку на координатах x y 
void draw_string(int x, int y, const char* str, WORD color) {
    for (int i = 0; str[i] != '\0'; i++) {
        draw_char(x + i, y, str[i], color);
    }
}

//отрисовка меню
void draw_menu(int curret_choice_idx){
    clear_buffer(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    draw_string(0,2, "DUNGEON", FOREGROUND_INTENSITY | FOREGROUND_GREEN);

    // printf("%d", curret_choice_idx);

    if (curret_choice_idx == 0){
        draw_string(0,5, "NEW GAME", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,5, "NEW GAME", FOREGROUND_INTENSITY);
    }

    if (curret_choice_idx == 1){
        draw_string(0,7, "LOAD GAME", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,7, "LOAD GAME", FOREGROUND_INTENSITY);
    }

    if (curret_choice_idx == 2){
        draw_string(0,9, "HELP", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,9, "HELP", FOREGROUND_INTENSITY);
    }

    if (curret_choice_idx == 3){
        draw_string(0,11, "QUIT", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,11, "QUIT", FOREGROUND_INTENSITY);
    }

    render_buffer(hConsole);
}

// отрисовка меню паузы
void draw_pause_menu(int curret_choice_idx){
    clear_buffer(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    draw_string(0,2, "PAUSE", FOREGROUND_INTENSITY | FOREGROUND_GREEN);

    // printf("%d", curret_choice_idx);

    if (curret_choice_idx == 0){
        draw_string(0,5, "CONTINUE", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,5, "CONTINUE", FOREGROUND_INTENSITY);
    }

    if (curret_choice_idx == 1){
        draw_string(0,7, "SAVE GAME", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,7, "SAVE GAME", FOREGROUND_INTENSITY);
    }
    if (curret_choice_idx == 2){
        draw_string(0,9, "LOAD GAME", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,9, "LOAD GAME", FOREGROUND_INTENSITY);
    }

    if (curret_choice_idx == 3){
        draw_string(0,11, "BACK TO MENU", FOREGROUND_INTENSITY | BACKGROUND_BLUE);
    }
    else{
        draw_string(0,11, "BACK TO MENU", FOREGROUND_INTENSITY);
    }

    render_buffer(hConsole);
}

// вывод массива целиком
void render_buffer(HANDLE hConsole) {
    COORD bufferSize = { (int)SCREEN_WIDTH, (int)SCREEN_HEIGHT};
    COORD bufferCoord = { 0, 0 };
    SMALL_RECT writeRegion = { 0, 0, (int)(SCREEN_WIDTH - 1), (int)(SCREEN_HEIGHT - 1) };

    WriteConsoleOutputA(
        hConsole,
        screenBuffer,
        bufferSize,
        bufferCoord,
        &writeRegion
    );
}

// отрисовываем команату и выходы
void draw_room(int quits[4], WORD color_wall, WORD color_door){
    draw_char(0, 0,'+', color_wall);
    draw_char(0,ROOM_HEIGHT+1, '+', color_wall);
    draw_char(ROOM_WIDTH+1, 0,'+', color_wall);
    draw_char(ROOM_WIDTH+1, ROOM_HEIGHT+1,'+', color_wall);


    // цикл ответственный за горизонтальные стены 
    for (int i = 1; i < ROOM_WIDTH+1; i++){
        draw_char(i,0,'-', color_wall);
        draw_char(i,ROOM_HEIGHT+1,'-', color_wall); 
        if (door_sills.width[0] <= i-1 && i-1 < door_sills.width[1]){
            // i-1 тк мы начинаем с еденицы
            if (quits[0]!=0){
                draw_char(i,ROOM_HEIGHT+1,'-', color_door); 
            }
            if (quits[2]!=0){
                draw_char(i,0,'-', color_door); 
            }
        }
    }

    
    // цикл ответственный за веритикальные стены 
    for (int i = 1; i < ROOM_HEIGHT+1; i++){
        draw_char(0,i,'|', color_wall);
        draw_char(ROOM_WIDTH+1,i,'|', color_wall); 

        if (door_sills.height[0] <= i-1 && i-1 < door_sills.height[1]){
            // i-1 тк мы начинаем с еденицы
            if (quits[1]!=0){
                draw_char(0,i,'|', color_door);
            }
            if (quits[3]!=0){
                draw_char(ROOM_WIDTH+1,i,'|', color_door); 
            }
        }
    }    


}

//отрисовываем комнаты и объекты в ней
void render_room(render_input_def coords){
    clear_buffer(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    draw_room(coords.quits_data, FOREGROUND_GREEN, FOREGROUND_RED);

    // добавляем +1 так как у нас визуализация сдвинута на 1 по диагонали
    draw_char(coords.hero_coords[0]+1, coords.hero_coords[1]+1, '&', FOREGROUND_INTENSITY); 
    if (coords.monster_coords[0] != -1){
        draw_char(coords.monster_coords[0]+1, coords.monster_coords[1]+1, '@', FOREGROUND_RED);
    }
    if (coords.treasure_coords[0] != -1){
        draw_char(coords.treasure_coords[0]+1, coords.treasure_coords[1]+1, '*', FOREGROUND_RED | FOREGROUND_GREEN);
    }

    render_buffer(hConsole);

}


void draw_scale(int x, int y, int scale_len, int current_value, int total_value){
    if (current_value == 0){
        for (int i = 0; i < scale_len; i++)
            {
                draw_char(x+i, y, ' ', BACKGROUND_RED);
            }
    }
     
    else{
        for (int i = 0; i < scale_len; i++){
            if (i < (current_value*scale_len)/total_value){
                draw_char(x+i, y, ' ', BACKGROUND_GREEN);
            }
            else{
                draw_char(x+i, y, ' ', BACKGROUND_RED);
            }
        }
    }
}

void render_combat(short int die_value, short int total_monster_health, short int current_monster_health){
    int separator_y = SCREEN_HEIGHT / 2; 
    WORD color_outline = FOREGROUND_GREEN;
    int health_scale_len = 10;


    clear_buffer(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    draw_char(SCREEN_WIDTH/2, separator_y/2 + 1, '@', FOREGROUND_RED); // ну типа враг
    draw_char(SCREEN_WIDTH/2, separator_y/2 - 1, '&', FOREGROUND_INTENSITY); // ну типа я


    for (int i = 1; i < SCREEN_WIDTH; i++){
        draw_char(i,0,'-', color_outline);
        draw_char(i,SCREEN_HEIGHT-1,'-', color_outline);
    }
    for (int i = 1; i < SCREEN_HEIGHT; i++){
        draw_char(0,i,'|', color_outline);
        draw_char(SCREEN_WIDTH-1,i,'|', color_outline);
    }

    for (int i = 1; i < SCREEN_WIDTH; i++){
        draw_char(i,separator_y,'-', color_outline);
    }

    draw_char(0, 0,'+', color_outline);
    draw_char(0,SCREEN_HEIGHT-1, '+', color_outline);
    draw_char(SCREEN_WIDTH-1, 0,'+', color_outline);
    draw_char(SCREEN_WIDTH-1, SCREEN_HEIGHT-1,'+', color_outline);

    draw_char(0, separator_y,'+', color_outline);
    draw_char(SCREEN_WIDTH-1, separator_y,'+', color_outline);





    draw_string(1, separator_y + 2, "ENEMY", FOREGROUND_INTENSITY);

    draw_string(1, separator_y + 4, "HERO", FOREGROUND_INTENSITY);

    draw_scale(8, separator_y + 2, health_scale_len, current_monster_health, total_monster_health);

    draw_scale(8, separator_y + 4, health_scale_len, hero.curret_health, hero.health);

    // Кубик в правом нижнем углу; до броска показываем прочерк.
    int die_x = SCREEN_WIDTH - 11;
    int die_y = separator_y + 2;
    char die_char = (die_value >= 1 && die_value <= 6) ? '0' + die_value : '-';

    draw_string(die_x, die_y,     "  +-----+", color_outline);
    draw_string(die_x, die_y + 1, " /     /|", color_outline);
    draw_string(die_x, die_y + 2, "+-----+ |", color_outline);
    draw_string(die_x, die_y + 3, "|     |/", color_outline);
    draw_string(die_x, die_y + 4, "+-----+", color_outline);
    draw_char(die_x + 3, die_y + 3, die_char, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    render_buffer(hConsole);

}

