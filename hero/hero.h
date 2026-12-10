#ifndef HERO_H
#define HERO_H

#include "../dataclasses/dataclasses.h"
#include "../treasures/treasures.h"
#include "../input/input.h"
#include "../render/render.h"


int add_to_inventory(int treasure_id);
int remove_from_inventory(int index);
int play_inventory(void);
void update_experience(void);

#endif
