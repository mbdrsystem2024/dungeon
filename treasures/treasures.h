#ifndef TREASURES_H
#define TREASURES_H

#include <stdlib.h>

#include "../dataclasses/dataclasses.h"

int treasure_append(Treasure_node **first_node, int id, TreasureDef treasure);

Treasure_node *find_treasure(Treasure_node *first_node, int id);

Treasure_node *remove_treasure(Treasure_node *first_node, int id);

int terminate_treasures_list(Treasure_node **first_node);

short int treasures_len(Treasure_node *first_node);

#endif
