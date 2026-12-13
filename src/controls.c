#include "game.h"
#include "controls.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_mutex.h>
#include <SDL2/SDL_scancode.h>
void handle_keys(Game *game, Player* player, float dt) {
	const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
	player_update(player, keyboard, dt);
  if (game->event.key.type == SDL_KEYUP) {
    return;
  }
}

void player_update(Player *player, const Uint8 *keyboard, float dt) {
  float dx = 0.0f, dy = 0.0f;
  if (keyboard[SDL_SCANCODE_W])
    dy -= 1.0f;
  if (keyboard[SDL_SCANCODE_A])
    dx -= 1.0f;
  if (keyboard[SDL_SCANCODE_S])
    dy += 1.0f;
  if (keyboard[SDL_SCANCODE_D])
    dx += 1.0f;

  if (dx != 0 && dy != 0) {
    dx *= 0.7071f;
    dy *= 0.7071f;
  }

  player->x += dx * player->speed * dt;
  player->y += dy * player->speed * dt;
}
