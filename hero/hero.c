#include "hero.h"

int add_to_inventory(int treasure_id){
    Treasure_node *buff_node = find_treasure(treasures_list, treasure_id);
    if (buff_node == NULL){
        return 0;
    }
    TreasureDef treasure = buff_node->data;
    if (hero.curret_capacity + treasure.weight > hero.capacity + treasure.capacity_bonus){
        return 0;
    }

    int *new_inventory = realloc(inventory, (inventory_count + 1) * sizeof(int));
    if (new_inventory == NULL){
        return -1;
    }
    inventory = new_inventory;
    inventory[inventory_count++] = treasure_id;

    hero.power += treasure.power;
    hero.health += treasure.health;
    hero.capacity += treasure.capacity_bonus;
    hero.curret_capacity += treasure.weight;
    return 1;
}

int remove_from_inventory(int index){
    if (index < 0 || index >= inventory_count){
        return 0;
    }
    Treasure_node *node = find_treasure(treasures_list, inventory[index]);
    if (node == NULL){
        return 0;
    }
    TreasureDef treasure = node->data;
    if (hero.curret_capacity - treasure.weight > hero.capacity - treasure.capacity_bonus){
        return 0;
    }

    hero.power -= treasure.power;
    hero.health -= treasure.health;
    hero.capacity -= treasure.capacity_bonus;
    hero.curret_capacity -= treasure.weight;
    if (hero.curret_health > hero.health){
        hero.curret_health = hero.health;
    }

    for (int i = index; i < inventory_count - 1; i++){
        inventory[i] = inventory[i + 1];
    }
    inventory_count--;
    if (inventory_count == 0){
        free(inventory);
        inventory = NULL;
    }
    return 1;
}

int play_inventory(void){
    RoomDef *room = &rooms[current_room];
    int is_esc = 0;
    int curret_choice_idx = 0;
    int previous_keys = 3; // блокируем зажатие
    char *message = "";

    while (is_esc == 0){
        int choice = process_inventory(&curret_choice_idx, inventory_count + room->treasure_count, &is_esc, &previous_keys);

        if (choice == 1 && curret_choice_idx >= inventory_count && !is_esc){
            int index = curret_choice_idx - inventory_count;
            if (index < room->treasure_count){
                if (hero.hero_coords[0] != ROOM_WIDTH / 2 || hero.hero_coords[1] != ROOM_HEIGHT / 2){
                    message = "Stand on * to can pick up";
                }
                else{
                    int result = add_to_inventory(room->treasure_ids[index]);

                    if (result == -1){
                        printf("недостаточно памяти");
                        Sleep(1000);
                    }
                    else if (result == 0){
                        message = "droped";

                    }
                    if (result == 1){
                        for (int i = index; i < room->treasure_count - 1; i++){
                            room->treasure_ids[i] = room->treasure_ids[i + 1];
                        }
                        room->treasure_ids[--room->treasure_count] = 0;
                        message = "Picked up";
                    }
                }
            }
        }
        if (choice == -1 && curret_choice_idx < inventory_count && !is_esc){
            if (room->treasure_count == MAX_ROOM_TREASURES){
                message = "no space on floor";
            }
            else{
                int id = inventory[curret_choice_idx];
                if (remove_from_inventory(curret_choice_idx) == 1){
                    room->treasure_ids[room->treasure_count++] = id;
                    message = "dropped";
                }
                else{
                    message = "cant drop, to heavy without it";
                }
            }
        }

        int count = inventory_count + room->treasure_count;
        if (curret_choice_idx >= count){
            curret_choice_idx = count > 0 ? count - 1 : 0;
        }
        render_inventory(curret_choice_idx, inventory, inventory_count,
            room->treasure_ids, room->treasure_count, message);
        Sleep(100);
    }

    // чтобы тот же esc не открыл паузу
    while (GetAsyncKeyState(VK_ESCAPE) & 0x8000){
        Sleep(10);
    }
    return 1;
}

void level_up(void){
    int free_points = hero.level;
    int last_choice = -1;
    int enter_down = 1; // ждём отпускания Enter после боя
    while(free_points != 0){
        int is_choice_made = 0;
        int curret_choice_idx = 0;
        int is_esc = 0;
        while (is_choice_made == 0 && is_esc == 0){
            render_level_up(curret_choice_idx, free_points);
            is_choice_made = process_level_up(&curret_choice_idx, 3, &is_esc, &enter_down);
        }
        if (is_choice_made == 1){
            switch (curret_choice_idx){
                case 0:
                    hero.power++;
                    last_choice = 0;
                    break;
                case 1:
                    hero.health++;
                    last_choice = 1;
                    break;
                case 2:
                    hero.capacity++;
                    last_choice = 2;
                    break;
            }
            free_points--;
        }
        else if(is_esc == 1 && last_choice != -1){
                switch (last_choice){
                case 0:
                    hero.power--;
                    break;
                case 1:
                    hero.health--;
                    break;
                case 2:
                    hero.capacity--;
                    break;
            }
            last_choice = -1;
            free_points++;
        }
    }
    hero.level++;
}

void update_experience(void){
    while (hero.experience >= hero.level*10)
    {
        hero.experience = hero.experience - hero.level*10;
        level_up();
        
    }
}
