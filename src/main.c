#include "controls.h"
#include "game.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <stdlib.h>

int main() {
  Window window;
  Game game;
  Player player;
  Slime slime;
  if (sdl_initialize(&game, &window)) {
    game_cleanup(&game);
    return EXIT_FAILURE;
  };
  init_player(&game, &player);
  init_slime(&game, &slime);
  Uint64 previous_time = SDL_GetPerformanceCounter();
  while (game.running) {
    handle_controls(&game, &player, &slime, &previous_time);
    handle_render(&window, &game, &player, &slime);
  }
  return EXIT_SUCCESS;
  game_cleanup(&game);
}
