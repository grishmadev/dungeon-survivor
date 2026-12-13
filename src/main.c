#include "controls.h"
#include "game.h"
#include "utils.h"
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
  if (sdl_initialize(&game)) {
    game_cleanup(&game);
    return EXIT_FAILURE;
  };
  player_init(&game, &player);
  Uint64 previous_time = SDL_GetPerformanceCounter();
  while (game.running) {
    while (SDL_PollEvent(&game.event)) {
      if (game.event.type == SDL_QUIT)
        game.running = 0;
    }
    setup_screen(&game);
    float dt = get_time_per_frame(&previous_time);
    render_floor(&game);
    render_player(&game, &player);
    handle_keys(&game, &player, dt);
    SDL_RenderPresent(game.renderer);
  }
  game_cleanup(&game);
  printf("Program ran successfully.\n");
  return EXIT_SUCCESS;
}
