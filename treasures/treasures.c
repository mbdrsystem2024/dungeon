#include "treasures.h"
//ПРЕДУПРЕЖДЕНИЕ. аналогично enemies.c

int treasure_append(Treasure_node **first_node, int id, TreasureDef treasure){
    Treasure_node *new_node = malloc(sizeof(Treasure_node));

    if (new_node == NULL){
        return -1;
    }

    new_node->id = id;
    new_node->data = treasure;
    new_node->next = NULL;

    if (*first_node == NULL){
        *first_node = new_node;
        return 1;
    }

    Treasure_node *current_node = *first_node;
    while (current_node->next != NULL){
        current_node = current_node->next;
    }

    current_node->next = new_node;
    return 1;
}


Treasure_node *find_treasure(Treasure_node *first_node, int id){
    Treasure_node *current_node = first_node;
    while (current_node != NULL && current_node->id != id){
        current_node = current_node->next;
    }

    return current_node;
}


Treasure_node *remove_treasure(Treasure_node *first_node, int id){
    if (first_node == NULL){
        return NULL;
    }

    Treasure_node *current_node = first_node;
    if (current_node->id == id){
        current_node = current_node->next;
        free(first_node);
        return current_node;
    }

    Treasure_node *next_node = first_node->next;
    while (next_node != NULL){
        if (next_node->id == id){
            current_node->next = next_node->next;
            free(next_node);
            return first_node;
        }

        current_node = next_node;
        next_node = current_node->next;
    }

    return first_node;
}


int terminate_treasures_list(Treasure_node **first_node){
    Treasure_node *current_node = *first_node;
    while (current_node != NULL){
        Treasure_node *next_node = current_node->next;
        free(current_node);
        current_node = next_node;
    }

    *first_node = NULL;
    return 1;
}


short int treasures_len(Treasure_node *first_node){
    Treasure_node *current_node = first_node;
    short int counter = 0;
    while (current_node != NULL){
        counter = counter + 1;
        current_node = current_node -> next;
    }
    return counter;
}
