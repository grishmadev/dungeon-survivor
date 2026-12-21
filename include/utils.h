#ifndef UTILS_H
#define UTILS_H
#include "game.h"
#include <SDL2/SDL_stdinc.h>
float get_time_per_frame(Uint64 *current_time);
int get_random(int limit);

// Handling mobs in game
int init_enemies(Enemies *enemies);
int add_enemy(Enemies *enemies, Enemy enemy);
int remove_enemy(Enemies *enemies, int id);

#endif
