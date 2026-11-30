#include "combat.h"


int play_combat(short int enemy_id){
    EnemyDef enemy = enemies[enemy_id];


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
        return 1;

}