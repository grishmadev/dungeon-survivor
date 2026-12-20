#ifndef CONTROLS_H
#define CONTROLS_H
#include "game.h"
#include <SDL2/SDL_events.h>

void handle_controls(Window *window, Game *game, Player *player,
                     Skeleton *skeleton, Uint64 *previous_time);
void update_player(Player *player, Game *game, const Uint8 *keyboard, float dt);
void update_skeleton(Player *player, Skeleton *skeleton, float dt);
#endif
