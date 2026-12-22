#ifndef UTILS_H
#define UTILS_H
#include "game.h"
#include <SDL2/SDL_stdinc.h>
#include <stdint.h>
float get_time_per_frame(Uint64 *current_time);
int get_random(int limit);

// Handling mobs in game
int init_enemies(Enemies *enemies);
uint64_t add_enemy(Enemies *enemies, Enemy enemy);
int remove_enemy(Enemies *enemies, uint64_t id);
void destroy_enemies(Enemies *enemies);

int get_score_for(EnemyType type);
int set_high_score(Uint64 score);
Uint64 get_high_score(void);

#endif
