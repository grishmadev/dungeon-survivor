#ifndef CONTROLS_H
#define CONTROLS_H
#include "game.h"
#include <SDL2/SDL_events.h>

void handle_keys(Game *game, Player* player, float dt);
void player_update(Player *player, Game *game, const Uint8 *keyboard, float dt);
#endif
