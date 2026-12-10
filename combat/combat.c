#include "combat.h"


int play_combat(short int enemy_id){
    Enemy_node *enemy_node = find_enemy(enemies_list, enemy_id);

    if (enemy_node == NULL) {
        return 0; // ошибка, врааг нет
    }   

    EnemyDef enemy = enemy_node -> data;




    short int total_moster_health = enemy.health;
    short int current_monster_health = enemy.health;

    short int flag = 0;

    render_combat(0, total_moster_health, current_monster_health);
    while (flag == 0){
        // ХОД ГЕРОЯ
        

        while (process_combat() == 0){}

        int dice = rand() % 6 + 1;
        int damage = dice * hero.power;

        current_monster_health = current_monster_health - damage;
        render_combat(dice, total_moster_health, current_monster_health);


        if (hero.curret_health <= 0 || current_monster_health <= 0){
            flag = 1;
            continue;
        }

        // ХОД ВРАГА

        while (process_combat() == 0){}

        dice = rand() % 6 + 1;
        damage = dice * enemy.power;

        hero.curret_health = hero.curret_health - damage;

        render_combat(dice, total_moster_health, current_monster_health);

        if (hero.curret_health <= 0 || current_monster_health <= 0){
            flag = 1;
        }
    }
    
    if (hero.curret_health <= 0){
        return -1;
    }
    hero.experience = hero.experience + enemy.level;
    update_experience();
    enemies_list = remove_enemy(enemies_list, enemy_id);

    return 1;
}



int play_final_combat(void){
    short int total_moster_health = final_boss.health;
    short int current_monster_health = final_boss.health;

    short int flag = 0;

    render_final_combat(0, total_moster_health, current_monster_health, 0);
    while (flag == 0){
        // ХОД ГЕРОЯ
        

        while (process_combat() == 0){}

        int dice = rand() % 6 + 1;
        int damage = dice * hero.power;

        current_monster_health = current_monster_health - damage;
        render_final_combat(dice, total_moster_health, current_monster_health, 0);


        if (hero.curret_health <= 0 || current_monster_health <= 0){
            flag = 1;
            continue;
        }

        // ХОД ВРАГА

        while (process_combat() == 0){}

        // тут короче финальный босс может своровать часть хп.

        if (rand() % 10 >= 3 || current_monster_health == total_moster_health){
            dice = rand() % 6 + 1;
            damage = dice * final_boss.power;

            hero.curret_health = hero.curret_health - damage;

            render_final_combat(dice, total_moster_health, current_monster_health, 0);

            if (hero.curret_health <= 0 || current_monster_health <= 0){
                flag = 1;
            }
        }
        else {
            dice = rand() % 6 + 1;
            damage = dice * final_boss.power / 2;

            hero.curret_health = hero.curret_health - damage;

            current_monster_health = current_monster_health + damage;
            if (current_monster_health > total_moster_health){
                current_monster_health = total_moster_health;
            }

            render_final_combat(dice, total_moster_health, current_monster_health, 1);

            if (hero.curret_health <= 0 || current_monster_health <= 0){
                flag = 1;
            }
        }

    }

    if (hero.curret_health <= 0){
        return -1;
    }

    render_final_combat(0, total_moster_health, current_monster_health, 2);
    return 1;
}
