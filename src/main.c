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
  window_init(&window, &game);
  while (window.state == GAME_RESTART || window.state == GAME_START) {
    Uint64 previous_time = SDL_GetPerformanceCounter();
    if (sdl_init(&game, &window)) {
      game_cleanup(&game);
      return EXIT_FAILURE;
    };
    init_player(&game);
    while (game.running) {
      handle_controls(&window, &game, &previous_time);
      handle_render(&window, &game);
    }
  }
  game_cleanup(&game);
  return EXIT_SUCCESS;
}
