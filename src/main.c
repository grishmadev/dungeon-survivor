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
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  Game game;
  Player player;
  Slime slime;
  if (sdl_initialize(&game)) {
    game_cleanup(&game);
    return EXIT_FAILURE;
  };
  init_player(&game, &player);
  init_slime(&game, &slime);
  Uint64 previous_time = SDL_GetPerformanceCounter();
  while (game.running) {
    handle_controls(&game, &player, &slime, &previous_time);
    handle_render(&game, &player, &slime);
  }
  printf("Program ran successfully.\n");
  return EXIT_SUCCESS;
  game_cleanup(&game);
}
