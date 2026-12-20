#include "game.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_keycode.h>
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

void load_texture(SDL_Renderer *renderer, const char *path,
                  SDL_Texture **target) {
  *target = IMG_LoadTexture(renderer, path);
  if (!target)
    fprintf(stderr, "Sprite loading error: %s\n", IMG_GetError());
}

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
  window->h1_font = TTF_OpenFont("assets/fonts/zedmono-bold.ttf", 20);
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

  // Initializing Textures
  // PLayer
  PlayerTextures player_textures;
  load_texture(game->renderer, "assets/sprites/man/idle-down.png",
               &player_textures.idle_down);
  load_texture(game->renderer, "assets/sprites/man/idle-side.png",
               &player_textures.idle_side);
  load_texture(game->renderer, "assets/sprites/man/idle-up.png",
               &player_textures.idle_up);
  load_texture(game->renderer, "assets/sprites/man/run-down.png",
               &player_textures.run_down);
  load_texture(game->renderer, "assets/sprites/man/run-side.png",
               &player_textures.run_side);
  load_texture(game->renderer, "assets/sprites/man/run-up.png",
               &player_textures.run_up);
  load_texture(game->renderer, "assets/sprites/man/hit-down.png",
               &player_textures.hit_down);
  load_texture(game->renderer, "assets/sprites/man/hit-side.png",
               &player_textures.hit_side);
  load_texture(game->renderer, "assets/sprites/man/hit-up.png",
               &player_textures.hit_up);
  game->textures.player = player_textures;
  // Skeleton
  SkeletonTextures skeleton_textures;
  int tw, th;
  load_texture(game->renderer, "assets/sprites/skeleton/idle.png",
               &skeleton_textures.idle);
  load_texture(game->renderer, "assets/sprites/skeleton/run.png",
               &skeleton_textures.run);
  load_texture(game->renderer, "assets/sprites/skeleton/death.png",
               &skeleton_textures.death);
  game->textures.skeleton = skeleton_textures;

  SDL_QueryTexture(skeleton_textures.run, NULL, NULL, &tw, &th);
  game->textures.skeleton.run_dims = (Dims){tw, th};

  SDL_QueryTexture(skeleton_textures.idle, NULL, NULL, &tw, &th);
  game->textures.skeleton.idle_dims = (Dims){tw, th};

  SDL_QueryTexture(skeleton_textures.death, NULL, NULL, &tw, &th);
  game->textures.skeleton.death_dims = (Dims){tw, th};
  // Initialing button `Play`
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
    float skeleton_w_half = skeleton->w / 2.0f;
    float skeleton_h_half = skeleton->h / 2.0f;
    float player_w_half = player->w / 2.0f;
    float player_h_half = player->h / 2.0f;
    // checks if the mob is within the player's range.
    // If so reduce damage
    if (skeleton->x + skeleton_w_half > player->x - player_w_half &&
        skeleton->x - skeleton_w_half < player->x + player_w_half &&
        skeleton->y + skeleton_h_half > player->y - player_h_half &&
        skeleton->y - skeleton_h_half < player->y + player_h_half &&
        skeleton->attack_interval <= 0.0f) {
      player->health -= skeleton->damage;
      skeleton->attack_interval = 1.0f;
      if (player->health <= 0.0f)
        window->state = GAME_OVER;
    }

    if (player->attack_interval > 0.0f &&
        player->attack_interval < PLAYER_ATTACK_INTERVAL &&
        player->x + player->attack_radius >= skeleton->x - skeleton_w_half &&
        player->x - player->attack_radius <= skeleton->x + skeleton_w_half &&
        player->y + player->attack_radius >= skeleton->y - skeleton_h_half &&
        player->y - player->attack_radius <= skeleton->y + skeleton_h_half) {
      skeleton->health -= player->damage;
    }
    // logic ends
    render_player(game, player);
    render_skeleton(game, skeleton);
  } else if (window->state == GAME_PAUSED) {
    render_game_paused(window, game);
  } else {
    // GAME OVER state
    render_game_over(window, game);
  }
  SDL_RenderPresent(game->renderer);
};

void render_game_over(Window *window, Game *game) {
  const char *text = "GAME OVER";
  Dims dims;
  TTF_SizeUTF8(window->h1_font, text, &dims.w, &dims.h);
  int x = (game->window_width - dims.w) / 2.0f,
      y = (game->window_height - dims.h) / 2.0f;
  render_text(window->h1_font, game, text, x, y,
              (SDL_Color){255, 255, 255, 255});
}

void render_game_paused(Window *window, Game *game) {
  const char *text = "GAME PAUSED";
  Dims dims;
  TTF_SizeUTF8(window->h1_font, text, &dims.w, &dims.h);
  int x = (game->window_width - dims.w) / 2.0f,
      y = (game->window_height - dims.h) / 2.0f;
  render_text(window->h1_font, game, text, x, y,
              (SDL_Color){255, 255, 255, 255});
}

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

void render_health_bar(Game *game, Player *player) {
  SDL_Rect health_rect_outline = {10, 10, 200, 30};
  SDL_SetRenderDrawColor(game->renderer, 150, 150, 150, 255);
  SDL_RenderDrawRect(game->renderer, &health_rect_outline);
  SDL_Rect health_rect = {10, 10, ((float)player->health / 100.0f) * 200.0f,
                          30};
  SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
  SDL_RenderFillRect(game->renderer, &health_rect);
}

void init_player(Game *game, Player *player) {
  player->w = 20;
  player->h = 30;
  player->x = (float)game->window_width / 2;
  player->y = (float)game->window_height / 2;
  player->health = 100;
  player->speed = 110.0f;
  player->damage = 10;
  player->attack_interval = 0.0f;
  player->direction.y = -1;
  player->direction.x = 0;
  player->cur_frame = 0;
  player->attack_radius = 20;
  player->moving = 0;
}

void render_player(Game *game, Player *player) {

  // NOTE: Used for debugging
  //
  // SDL_Rect rect = {player->x - ((float)player->w / 2),
  //                  player->y - ((float)player->h / 2), player->w, player->h};
  // SDL_SetRenderDrawColor(game->renderer, 100, 255, 80, 100);
  // SDL_RenderFillRect(game->renderer, &rect);

  int attacking = player->attack_interval != 0.0f;
  if (player->animation_timer >= 0.12f) {
    player->animation_timer = 0.0f;
    // if attacking, put hit frames
    // else if moving, put run frarmes
    // else put idle frames
    int frames = attacking        ? PLAYER_HIT_FRAMES
                 : player->moving ? PLAYER_RUN_FRAMES
                                  : PLAYER_IDLE_FRAMES;
    player->cur_frame = (player->cur_frame + 1) % frames;

    // if player is attacking & attack animation is at its last frame
    if (player->attack_interval >= PLAYER_ATTACK_INTERVAL)
      player->attack_interval = 0;
  }
  SDL_Rect src = {PLAYER_FRAME_SIZE * player->cur_frame, 0, PLAYER_FRAME_SIZE,
                  PLAYER_FRAME_SIZE};
  SDL_Rect dst = {player->x - ((float)PLAYER_FRAME_SIZE / 2),
                  player->y - ((float)PLAYER_FRAME_SIZE / 2), PLAYER_FRAME_SIZE,
                  PLAYER_FRAME_SIZE};
  if (player->direction.x == -1)
    SDL_RenderCopyEx(game->renderer,
                     attacking        ? game->textures.player.hit_side
                     : player->moving ? game->textures.player.run_side
                                      : game->textures.player.idle_side,
                     &src, &dst, 0.0, NULL, SDL_FLIP_HORIZONTAL);
  else if (player->direction.x == 1)
    SDL_RenderCopy(game->renderer,
                   attacking        ? game->textures.player.hit_side
                   : player->moving ? game->textures.player.run_side
                                    : game->textures.player.idle_side,
                   &src, &dst);
  else if (player->direction.y == -1)
    SDL_RenderCopy(game->renderer,
                   attacking        ? game->textures.player.hit_down
                   : player->moving ? game->textures.player.run_down
                                    : game->textures.player.idle_down,
                   &src, &dst);
  else if (player->direction.y == 1)
    SDL_RenderCopy(game->renderer,
                   attacking        ? game->textures.player.hit_up
                   : player->moving ? game->textures.player.run_up
                                    : game->textures.player.idle_up,
                   &src, &dst);
  render_health_bar(game, player);
}

void init_skeleton(Game *game, Skeleton *skeleton) {
  skeleton->h = 28;
  skeleton->w = 16;
  skeleton->damage = 10;
  skeleton->health = 40;
  skeleton->speed = 50.0f;
  skeleton->detect_radius = 400;
  skeleton->animation_timer = .0f;
  skeleton->attack_interval = 1.0f;
  skeleton->is_dead = 0;
  skeleton->cur_frame = 0;
  // TODO : make sure skeleton isn't generated right beside the player
  // i.e, Create a restrictive boundary around the player where slime cannot be
  // spawned
  skeleton->x = (int)get_random(game->window_width - skeleton->w);
  skeleton->y = (int)get_random(game->window_height - skeleton->h);
}

void render_skeleton(Game *game, Skeleton *skeleton) {
  // NOTE: For debugging
  //
  // SDL_Rect rect = {skeleton->x - ((float)skeleton->w / 2),
  //                  skeleton->y - ((float)skeleton->h / 2), skeleton->w,
  //                  skeleton->h};
  // SDL_SetRenderDrawColor(game->renderer, 255, 100, 0, 255);
  // SDL_RenderFillRect(game->renderer, &rect);

  if (skeleton->animation_timer >= 0.12f) {
    skeleton->animation_timer = 0.0f;
    int frames = skeleton->moving ? game->textures.skeleton.run_dims.w /
                                        game->textures.skeleton.run_dims.h
                                  : game->textures.skeleton.idle_dims.w /
                                        game->textures.skeleton.idle_dims.h;
    if (skeleton->moving)
      skeleton->cur_frame = (skeleton->cur_frame + 1) % frames;
    else
      skeleton->cur_frame = (skeleton->cur_frame + 1) % frames;
  }

  int frame_size = skeleton->moving ? game->textures.skeleton.run_dims.h
                                    : game->textures.skeleton.idle_dims.h;
  int dst_y = skeleton->moving ? frame_size * 0.75 : frame_size / 2.0f;
  SDL_Rect src = (SDL_Rect){frame_size * skeleton->cur_frame, 0, frame_size,
                            frame_size},
           dst = (SDL_Rect){(int)(skeleton->x - (float)frame_size / 2),
                            (int)(skeleton->y - dst_y), frame_size, frame_size};
  if (skeleton->direction == 1)
    SDL_RenderCopyEx(game->renderer,
                     skeleton->moving ? game->textures.skeleton.run
                                      : game->textures.skeleton.idle,
                     &src, &dst, 0.0, NULL, SDL_FLIP_HORIZONTAL);
  else
    SDL_RenderCopy(game->renderer,
                   skeleton->moving ? game->textures.skeleton.run
                                    : game->textures.skeleton.idle,
                   &src, &dst);
  printf("skeleton health: %d\n", skeleton->health);
}
