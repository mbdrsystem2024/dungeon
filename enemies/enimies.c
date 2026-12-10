#include "enemies.h"
// в некоторых случаях оно чистит голову. осторожно


// добавление врага в список
int enemy_append(Enemy_node **first_node, int id, EnemyDef enemy){
    Enemy_node *new_node = malloc(sizeof(Enemy_node));

    if (new_node == NULL){
            return -1;
        }

    new_node->id  = id;
    new_node->data = enemy;
    new_node->next = NULL;


    if (*first_node == NULL){
        *first_node = new_node;
        return 1;
    }
    else{
        Enemy_node *current_node = *first_node;

        while (current_node->next != NULL){
            current_node = current_node->next;
        }

        current_node->next = new_node;
        return 1;
    }
}


// поиск по id списка - возвращает указатель на структуру листа

Enemy_node *find_enemy(Enemy_node *first_node, int id){
    Enemy_node *current_node = first_node;
    while ((current_node != NULL) && (current_node->id != id)){
        current_node = current_node->next;
    }

    return current_node;
}


Enemy_node *remove_enemy(Enemy_node *first_node, int id){
    if (first_node == NULL){
        return NULL;
    }

    Enemy_node *current_node = first_node;
    
    if (current_node->id == id)//обрабатываем случай когда целевой id первый.
    {   
        current_node = current_node->next;
        free(first_node);
        return current_node;
    }

    Enemy_node *next_node = first_node -> next;
    while (next_node != NULL){
        if (next_node -> id == id){
            current_node->next = next_node->next;
            free(next_node);
            return first_node;
        }
        current_node = next_node;
        next_node = current_node -> next;
    }

   return first_node;
}

int terminate_enemies_list(Enemy_node **first_node){
    if (*first_node == NULL){
        return 1;
    }
    Enemy_node *current_node = *first_node;

    while (current_node != NULL){
        Enemy_node *next_node = current_node -> next;
        free(current_node);
        current_node = next_node;
    }

    *first_node = NULL;
    return 1;
}

short int enemies_len(Enemy_node *first_node){
    Enemy_node *current_node = first_node;
    short int counter = 0;
    while (current_node != NULL){
        counter = counter + 1;
        current_node = current_node -> next;
    }
    return counter;
}

