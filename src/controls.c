#include "controls.h"
#include "game.h"
#include "utils.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_mutex.h>
#include <SDL2/SDL_scancode.h>
#include <math.h>

void handle_controls(Game *game, Player *player, Skeleton *skeleton,
                     Uint64 *previous_time) {
  while (SDL_PollEvent(&game->event)) {
    if (game->event.type == SDL_QUIT || game->event.key.keysym.sym == SDLK_q)
      game->running = 0;
  }
  const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
  float dt = get_time_per_frame(previous_time);
  update_player(player, game, keyboard, dt);
  update_skeleton(player, skeleton, dt);
}

void update_player(Player *player, Game *game, const Uint8 *keyboard,
                   float dt) {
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
  if (player->x < 0)
    player->x = 0;
  else if (player->x + player->width > game->window_width)
    player->x = game->window_width - player->width;
  if (player->y < 0)
    player->y = 0;
  else if (player->y + player->height > game->window_height)
    player->y = game->window_height - player->height;
}

void update_skeleton(Player *player, Skeleton *skeleton, float dt) {
  skeleton->attack_interval -= dt;
  float dx = player->x - skeleton->x;
  float dy = player->y - skeleton->y;

  float dist_sqr = dx * dx + dy * dy;
  float detect_sqr = skeleton->detect_radius * skeleton->detect_radius;

  if (dist_sqr < 0.1f || dist_sqr > detect_sqr)
    return;

  float inv_dist = 1.0f / sqrtf(dist_sqr);

  float dir_x = dx * inv_dist;
  float dir_y = dy * inv_dist;

  skeleton->x += skeleton->speed * dir_x * dt;
  skeleton->y += skeleton->speed * dir_y * dt;
}
