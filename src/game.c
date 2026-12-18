#include "game.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

int sdl_initialize(Game *game, Window *window) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
    fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  if (TTF_Init() < 0) {
    fprintf(stderr, "TTF initialization failed: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  };

  if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
    fprintf(stderr, "Image initialization failed: %s\n", IMG_GetError());
    return EXIT_FAILURE;
  }

  // setting game state (menu at first)
  window->state = GAME_MENU;
  // initializing Header font
  window->h1_font = TTF_OpenFont("assets/fonts/zedmono-regular.ttf", 20);
  if (!window->h1_font) {
    printf("Font loading failed: %s\n", TTF_GetError());
    return EXIT_FAILURE;
  }
  window->button_font = TTF_OpenFont("assets/fonts/zedmono-regular.ttf", 16);
  if (!window->button_font) {
    printf("Font loading failed: %s\n", TTF_GetError());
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
  setup_screen(game);
  init_button(game, &game->components.play_button, "Play");
  game->running = 1;
  return EXIT_SUCCESS;
}

void game_cleanup(Game *game) {
  SDL_DestroyRenderer(game->renderer);
  SDL_DestroyWindow(game->window);
  SDL_Quit();
  exit(0);
}

void setup_screen(Game *game) {
  SDL_GetRendererOutputSize(game->renderer, &game->window_width,
                            &game->window_height);
}

void handle_render(Window *window, Game *game, Player *player,
                   Skeleton *skeleton) {
  SDL_RenderClear(game->renderer);
  setup_screen(game);
  render_floor(game);

  if (window->state == GAME_MENU) {
    render_game_menu(window, game, &game->components.play_button);
  } else if (window->state == GAME_PLAYING) {
    // logic handle_render
    if (skeleton->x < player->x + player->width &&
        skeleton->x + skeleton->width > player->x &&
        skeleton->y < player->y + player->height &&
        skeleton->y + skeleton->height > player->y &&
        skeleton->attack_interval <= 0.0f) {
      player->health -= skeleton->damage;
      skeleton->attack_interval = 1.0f;
    }
    // logic ends
    render_player(window, game, player);
    animate_player(game, player);
    render_skeleton(game, skeleton);
  } else if (window->state == GAME_PAUSED) {
  } else {
  }
  SDL_RenderPresent(game->renderer);
};

void render_game_menu(Window *window, Game *game, Button *button) {
  render_button(window, game, button);
}

void render_floor(Game *game) {
  SDL_SetRenderDrawColor(game->renderer, 25, 25, 29, 255);

  for (int y = 0; y < game->window_height; y += TILE_HEIGHT) {
    for (int x = 0; x < game->window_width; x += TILE_WIDTH) {
      SDL_Rect tile = {x, y, TILE_WIDTH, TILE_HEIGHT};
      // Draw floor
      SDL_SetRenderDrawColor(game->renderer, 100, 100, 100, 255);
      SDL_RenderFillRect(game->renderer, &tile);

      // Draw tiles
      SDL_SetRenderDrawColor(game->renderer, 80, 80, 80, 255);
      SDL_RenderDrawRect(game->renderer, &tile);

      // Draw small details
      SDL_SetRenderDrawColor(game->renderer, 62, 62, 68, 255);
      SDL_RenderDrawLine(game->renderer, x + 6, y + 8, x + 12, y + 8);
    }
  }
}

void render_text(TTF_Font *font, Game *game, const char *text, int x, int y,
                 SDL_Color color) {
  SDL_Surface *surface = TTF_RenderUTF8_Blended(font, text, color);
  if (!surface) {
    printf("Text rendering failed: %s\n", TTF_GetError());
    exit(1);
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(game->renderer, surface);
  if (!texture) {
    printf("Texture creation failed: %s\n", SDL_GetError());
    SDL_FreeSurface(surface);
    exit(1);
  }
  SDL_Rect rect = {x, y, surface->w, surface->h};
  SDL_RenderCopy(game->renderer, texture, NULL, &rect);
  SDL_DestroyTexture(texture);
  SDL_FreeSurface(surface);
}

void init_player(Game *game, Player *player) {
  player->width = 24;
  player->height = 24;
  player->x = (float)game->window_width / 2;
  player->y = (float)game->window_height / 2;
  player->health = 100;
  player->speed = 220.0f;
  player->damage = 10;
  player->attack_interval = 0.5f;
  player->texture =
      IMG_LoadTexture(game->renderer, "assets/sprites/man/idle-down.png");
  if (!player->texture) {
    fprintf(stderr, "Sprite loading error: %s\n", IMG_GetError());
    return;
  }
  player->frame = (Dims){64, 64};
  player->frame_count = 4;
}

void animate_player(Game *game, Player *player) {
  SDL_Rect src = {0, 0, player->frame.w, player->frame.h};
  SDL_Rect dst = {player->x, player->y, player->frame.w, player->frame.h};
  SDL_RenderCopy(game->renderer, player->texture, &src, &dst);
}

void render_health_bar(Game *game, Player *player) {
  SDL_Rect health_rect_outline = {10, 10, 200, 30};
  SDL_SetRenderDrawColor(game->renderer, 150, 150, 150, 255);
  SDL_RenderDrawRect(game->renderer, &health_rect_outline);
  SDL_Rect health_rect = {10, 10, ((float)player->health / 100.0f) * 200.0f,
                          30};
  SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
  SDL_RenderFillRect(game->renderer, &health_rect);
}

void render_player(Window *window, Game *game, Player *player) {
  SDL_Rect rect = {player->x, player->y, player->width, player->height};
  SDL_SetRenderDrawColor(game->renderer, 100, 100, 80, 255);
  SDL_RenderFillRect(game->renderer, &rect);
  if (window) {
  }
  render_health_bar(game, player);
}

void init_skeleton(Game *game, Skeleton *skeleton) {
  skeleton->height = 16;
  skeleton->width = 16;
  skeleton->damage = 10;
  skeleton->health = 40;
  skeleton->speed = 50.0f;
  skeleton->detect_radius = 400;
  // TODO : make sure skeleton isn't generated right beside the player
  // i.e, Create a restrictive boundary around the player where slime cannot be
  // spawned
  skeleton->x = (int)get_random(game->window_width - skeleton->width);
  skeleton->y = (int)get_random(game->window_height - skeleton->height);
}

void render_skeleton(Game *game, Skeleton *skeleton) {
  SDL_Rect rect = {skeleton->x, skeleton->y, skeleton->width, skeleton->height};
  SDL_SetRenderDrawColor(game->renderer, 255, 100, 0, 255);
  SDL_RenderFillRect(game->renderer, &rect);
}
