#include "game.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

int sdl_initialize(Game *game) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
    fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }
  game->window = SDL_CreateWindow(
      WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!game->window) {
    fprintf(stderr, "Create Window: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }
  game->renderer = SDL_CreateRenderer(
      game->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!game->renderer) {
    perror("Create Renderer");
    return EXIT_FAILURE;
  }

  game->running = 1;
  setup_screen(game);
  return EXIT_SUCCESS;
}

void game_cleanup(Game *game) {
  SDL_DestroyRenderer(game->renderer);
  SDL_DestroyWindow(game->window);
  SDL_Quit();
  exit(0);
}

void handle_render(Game *game, Player *player, Slime *slime) {
  setup_screen(game);
  render_floor(game);
  render_player(game, player);
  render_slime(game, slime);
  SDL_RenderPresent(game->renderer);
};

void setup_screen(Game *game) {
  SDL_GetRendererOutputSize(game->renderer, &game->window_width,
                            &game->window_height);
}

void render_floor(Game *game) {
  SDL_SetRenderDrawColor(game->renderer, 25, 25, 29, 255);
  SDL_RenderClear(game->renderer);

  for (int y = 0; y < game->window_height; y += TILE_HEIGHT) {

    for (int x = 0; x < game->window_width; x += TILE_WIDTH) {
      SDL_Rect tile = {x, y, TILE_WIDTH, TILE_HEIGHT};
      // Draw floor
      SDL_SetRenderDrawColor(game->renderer, 53, 53, 59, 255);
      SDL_RenderDrawRect(game->renderer, &tile);

      // Draw tiles
      SDL_SetRenderDrawColor(game->renderer, 30, 30, 34, 255);
      SDL_RenderDrawRect(game->renderer, &tile);

      // Draw small details
      SDL_SetRenderDrawColor(game->renderer, 62, 62, 68, 255);
      SDL_RenderDrawLine(game->renderer, x + 6, y + 8, x + 12, y + 8);
    }
  }
}

void init_player(Game *game, Player *player) {
  player->width = 24;
  player->height = 24;
  player->x = (float)game->window_width / 2;
  player->y = (float)game->window_height / 2;
  player->health = 100;
  player->speed = 440.0f;
}

void render_player(Game *game, Player *player) {
  SDL_Rect rect = {
      .x = player->x, .y = player->y, .w = player->width, .h = player->height};
  SDL_SetRenderDrawColor(game->renderer, 100, 100, 100, 255);
  SDL_RenderFillRect(game->renderer, &rect);
}

void init_slime(Game *game, Slime *slime) {
  slime->height = 16;
  slime->width = 16;
  slime->damage = 10;
  slime->health = 40;
  slime->speed = 80.0f;
  slime->detect_radius = 500;
  // NOTE: make sure slime isn't generated right beside the player
  // i.e, Create a restrictive boundary around the player where slime cannot be
  // spawned
  slime->x = (int)get_random(game->window_width - slime->width);
  slime->y = (int)get_random(game->window_height - slime->height);
}

void render_slime(Game *game, Slime *slime) {
  SDL_Rect rect = {slime->x, slime->y, slime->width, slime->height};
  SDL_SetRenderDrawColor(game->renderer, 255, 100, 0, 255);
  SDL_RenderFillRect(game->renderer, &rect);
}
