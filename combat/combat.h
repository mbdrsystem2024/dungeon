#ifndef COMBAT_H
#define COMBAT_H


#include <stdio.h>
#include <time.h>

#include "../dataclasses/dataclasses.h"
#include "../input/input.h"
#include "../render/render.h"
#include "../enemies/enemies.h"
#include "../treasures/treasures.h"
#include "../enemies/enemies.h"
#include "../hero/hero.h"


int play_combat(short int enemy_id);
int play_final_combat(void);

#endif