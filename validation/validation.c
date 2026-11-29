#include "../dataclasses/dataclasses.h"



int valid_input_data(int *x, int *y, int quits[4]){
    if (*y > ROOM_HEIGHT - 1){
        if ((door_sills.width[0] <= *x && *x < door_sills.width[1]) && (quits[0] != 0)){
            *y = 0;
            return 0;
        }
        else{
            *y = ROOM_HEIGHT - 1;
        }
    }
    if (*y < 0){
        if  ((door_sills.width[0] <= *x && *x < door_sills.width[1])  && (quits[2] != 0)){
            *y = ROOM_HEIGHT - 1;
            return 2;
        }
        else{
            *y = 0;
        }
    }

    if (*x < 0){
        if (((door_sills.height[0] <= *y && *y < door_sills.height[1])  && (quits[1] != 0))){
            *x = ROOM_WIDTH - 1;
            return 1;
        }
        else{
            *x = 0;
        }
    }

    if (*x > ROOM_WIDTH - 1){
        if ((door_sills.height[0] <= *y && *y < door_sills.height[1])  && (quits[3] != 0)){
            *x = 0;
            return 3;
        }
        else{
            *x = ROOM_WIDTH - 1;
        }
    }
    return -1;

}
