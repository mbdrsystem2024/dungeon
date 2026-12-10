#ifndef SAVE_H
#define SAVE_H
#define control_key 5381

#include <stdio.h>
#include <stdint.h>
#include <dirent.h>
#include <string.h>
#include <windows.h>

#include "../dataclasses/dataclasses.h"
#include "../enemies/enemies.h"
#include "../treasures/treasures.h"


int write_save(const char *file_name, int current_room);
int load_save(const char *filename);
uint32_t calculate_hash_code(const void *data, size_t size, uint32_t hash);

#endif