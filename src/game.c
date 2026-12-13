#include "game.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>

int sdl_initialize(Game *game) {
  if (SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stderr, "Image Error: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }
  game->window = SDL_CreateWindow(
      WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT,
      SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  if (!game->window) {
    perror("Create Window");
    return EXIT_FAILURE;
  }
  game->renderer =
      SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);
  if (!game->renderer) {
    perror("Create Renderer");
    return EXIT_FAILURE;
  }

  game->surface = SDL_GetWindowSurface(game->window);

  SDL_PollEvent(game->event);

  return EXIT_SUCCESS;
}

void game_cleanup(Game *game) {
  SDL_DestroyRenderer(game->renderer);
  SDL_DestroyWindow(game->window);
  SDL_Quit();
  exit(0);
}

void draw_screen(Game *game) {
  SDL_Rect rect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
  SDL_RenderDrawRect(game->renderer, &rect);
}
