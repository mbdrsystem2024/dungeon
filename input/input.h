#ifndef INPUT_H
#define INPUT_H

void process_input(int *x, int *y, int *is_esc);
int process_menu(int *curret_choice_idx, int points_num);
int process_combat(void);
int process_inventory(int *curret_choice_idx, int points_num, int *is_esc, int *previous_keys);
int process_level_up(int *curret_choice_idx, int points_num, int *is_esc, int *enter_down);

#endif
