#include "game.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  Game game;
  // SDL_Surface *hello_world = NULL;

  if (sdl_initialize(&game)) {
    game_cleanup(&game);
    return EXIT_FAILURE;
  };

  draw_screen(&game);

  // SDL_BlitSurface(hello_world, NULL, game.surface, NULL);
  // SDL_UpdateWindowSurface(game.window);

  int running = 1;
  SDL_Event event;
  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT)
        running = 0;
      SDL_Keycode code = event.key.keysym.sym;
      if (event.key.type == SDL_KEYUP)
        continue;
      if (code == SDLK_a) {
        printf("A pressed\n");
      } else if (code == SDLK_d) {
        printf("D pressed\n");
      } else if (code == SDLK_s) {
        printf("S pressed\n");
      } else if (code == SDLK_w) {
        printf("W pressed\n");
      };
    }
  }

  game_cleanup(&game);
  printf("Program ran successfully.\n");
  return EXIT_SUCCESS;
}
