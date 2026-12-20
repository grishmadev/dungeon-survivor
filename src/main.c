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
  Skeleton skeleton;
  if (sdl_initialize(&game, &window)) {
    game_cleanup(&game);
    return EXIT_FAILURE;
  };
  init_player(&game, &player);
  init_skeleton(&game, &skeleton);
  Uint64 previous_time = SDL_GetPerformanceCounter();
  while (game.running) {
    handle_controls(&window, &game, &player, &skeleton, &previous_time);
    handle_render(&window, &game, &player, &skeleton);
  }
  return EXIT_SUCCESS;
  game_cleanup(&game);
}
