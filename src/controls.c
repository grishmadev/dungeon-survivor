#include "controls.h"
#include "game.h"
#include "utils.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_mutex.h>
#include <SDL2/SDL_scancode.h>
#include <math.h>

void handle_controls(Window *window, Game *game, Uint64 *previous_time) {
  Player *player = &game->player;
  while (SDL_PollEvent(&game->event)) {
    if (game->event.type != SDL_KEYDOWN)
      continue;
    if (game->event.type == SDL_QUIT || game->event.key.keysym.sym == SDLK_q)
      game->running = 0;
    if (game->event.key.keysym.sym == SDLK_ESCAPE) {
      if (window->state == GAME_PLAYING)
        window->state = GAME_PAUSED;
      else if (window->state == GAME_PAUSED)
        window->state = GAME_PLAYING;
    }
  }

  // Do nothing when game paused
  const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
  float dt = get_time_per_frame(previous_time);
  if (window->state != GAME_PLAYING)
    return;
  update_player(player, game, keyboard, dt);
  for (size_t i = 0; i < game->enemies.count; i++) {
    Enemy *enemy = &game->enemies.enemy[i];
    update_enemy(player, enemy, dt);
  }
}

void update_player(Player *player, Game *game, const Uint8 *keyboard,
                   float dt) {
  player->animation_timer += dt;
  if (player->attack_interval >= 0.0f)
    player->attack_interval += dt;
  float dx = 0.0f, dy = 0.0f;

  if ((keyboard[SDL_SCANCODE_RETURN] || keyboard[SDL_SCANCODE_RETURN2]) &&
      player->attack_interval == -1.0f)
    // if pressed enter, attack, i.e, attack interval to 0
    player->attack_interval = 0.0f;

  if (keyboard[SDL_SCANCODE_W]) {
    player->direction.y = 1;
    dy -= 1.0f;
  }
  if (keyboard[SDL_SCANCODE_S]) {
    player->direction.y = -1;
    dy += 1.0f;
  }

  if (keyboard[SDL_SCANCODE_A]) {
    player->direction.x = -1;
    dx -= 1.0f;
  }
  if (keyboard[SDL_SCANCODE_D]) {
    player->direction.x = 1;
    dx += 1.0f;
  }
  player->moving = dx || dy ? 1 : 0;
  if (!dx && dy)
    player->direction.x = 0;

  if (dx != 0 && dy != 0) {
    dx *= 0.7071f;
    dy *= 0.7071f;
  }

  player->x += dx * player->speed * dt;
  player->y += dy * player->speed * dt;
  if (player->x - (player->w / 2.0f) < 0)
    player->x = player->w / 2.0f;
  else if (player->x + (player->w / 2.0f) > game->window_width)
    player->x = game->window_width - (player->w / 2.0f);
  if (player->y - (player->h / 2.0f) < 0)
    player->y = player->h / 2.0f;
  else if (player->y + (player->h / 2.0f) > game->window_height)
    player->y = game->window_height - (player->h / 2.0f);
}

void update_enemy(Player *player, Enemy *enemy, float dt) {
  enemy->attack_interval -= dt;
  enemy->animation_timer += dt;
  float dx = player->x - enemy->x;
  float dy = player->y - enemy->y;

  float dist_sqr = dx * dx + dy * dy;
  float detect_sqr = enemy->detect_radius * enemy->detect_radius;

  if (dist_sqr < 0.1f || dist_sqr > detect_sqr) {
    enemy->moving = 0;
    return;
  }
  enemy->moving = 1;
  enemy->direction = dx >= 0 ? -1 : 1;

  float inv_dist = 1.0f / sqrtf(dist_sqr);

  float dir_x = dx * inv_dist;
  float dir_y = dy * inv_dist;

  enemy->x += enemy->speed * dir_x * dt;
  enemy->y += enemy->speed * dir_y * dt;
}
