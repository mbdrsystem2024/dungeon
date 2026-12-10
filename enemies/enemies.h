#ifndef ENEMIES_H
#define ENEMIES_H

#include <stdlib.h>

#include "../dataclasses/dataclasses.h"

int enemy_append(Enemy_node **first_node, int id, EnemyDef enemy);

Enemy_node *find_enemy(Enemy_node *first_node, int id);

Enemy_node *remove_enemy(Enemy_node *first_node, int id);

int terminate_enemies_list(Enemy_node **first_node);

short int enemies_len(Enemy_node *first_node);

#endif