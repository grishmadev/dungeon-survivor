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
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

void load_texture(SDL_Renderer *renderer, const char *path,
                  SDL_Texture **target) {
  *target = IMG_LoadTexture(renderer, path);
  if (!target)
    fprintf(stderr, "Sprite loading error: %s\n", IMG_GetError());
}

int window_init(Window *window, Game *game) {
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

  Button *play_button = &game->components.play_button;
  init_button(game, play_button, "Play");
  play_button->pos.x = (game->window_width - play_button->dim.w) / 2.0f;
  play_button->type = PLAY;

  window->state = GAME_START;
  return 0;
}

int sdl_init(Game *game, Window *window) {
  game->level = 1;
  game->score = 0;
  sprintf(game->vars.level, "Level: 1");
  sprintf(game->vars.score, "Score: 0");
  if (window->state == GAME_START)
    window->state = GAME_MENU;
  else
    window->state = GAME_PLAYING;

  if (init_enemies(&game->enemies)) {
    perror("Enemies Init");
    return 1;
  };

  generate_mobs(game);

  game->running = 1;
  game->vars.high_score = get_high_score();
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

void handle_render(Window *window, Game *game) {
  SDL_RenderClear(game->renderer);
  setup_screen(game);
  render_floor(game);

  if (window->state == GAME_MENU) {
    render_game_menu(window, game, &game->components.play_button);
  } else if (window->state == GAME_PLAYING) {
    render_player(window, game);
    for (size_t i = 0; i < game->enemies.count;) {
      Enemy *enemy = &game->enemies.enemy[i];
      run_mob_logic(window, game, enemy);
      render_enemy(game, enemy);
      i++;
    }
    // logic ends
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
  Dims text_dims;
  TTF_SizeUTF8(window->h1_font, text, &text_dims.w, &text_dims.h);
  int t_x = (game->window_width - text_dims.w) / 2.0f,
      t_y = (game->window_height - text_dims.h) / 2.0f;

  render_text(window->h1_font, game, text, t_x, t_y,
              (SDL_Color){255, 255, 255, 255});

  Button button;
  int button_padding = 50;
  init_button(game, &button, "Try Again");
  button.pos.x = (game->window_width - button.dim.w) / 2.0f;
  button.pos.y = t_y + button_padding;
  button.type = TRY_AGAIN;
  render_button(window, game, &button);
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
  char hs[64];
  sprintf(hs, "High Score: %lu", game->vars.high_score);
  int t_w, t_h;
  TTF_SizeUTF8(window->h1_font, hs, &t_w, &t_h);

  t_w = (game->window_width - t_w) / 2.0f;
  t_h = (game->window_height - t_h) / 2.0f;
  render_text(window->h1_font, game, hs, t_w, t_h,
              (SDL_Color){255, 255, 255, 255});

  render_button(window, game, button);
  int button_pad = 50;
  button->pos.y = t_h + button_pad;
  button->pos.x = (game->window_width - button->dim.w) / 2.0f;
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

void render_player_health_bar(Game *game) {
  Player *player = &game->player;
  SDL_Rect health_rect_outline = {10, 10, 200, 30};
  SDL_SetRenderDrawColor(game->renderer, 150, 150, 150, 255);
  SDL_RenderDrawRect(game->renderer, &health_rect_outline);
  SDL_Rect health_rect = {10, 10, ((float)player->health / 100.0f) * 200.0f,
                          30};
  SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
  SDL_RenderFillRect(game->renderer, &health_rect);
}

void init_player(Game *game) {
  Player player;
  player.dim.w = 20;
  player.dim.h = 30;
  player.pos.x = (float)game->window_width / 2;
  player.pos.y = (float)game->window_height / 2;
  player.speed = 110.0f;
  player.health = 100;
  player.attack_interval = -1.0f;
  player.damage = 10;
  player.animation_timer = 1.0f;
  player.cur_frame = 0;
  player.direction.y = -1;
  player.direction.x = 0;
  player.attack_radius = 20;
  player.moving = 0;
  game->player = player;
}

void render_player(Window *window, Game *game) {
  // run game logic
  if (game->enemies.count <= 0) {
    game->level++;
    sprintf(game->vars.level, "Level: %lu", game->level);
    generate_mobs(game);
  }
  // end game logic
  Player *player = &game->player;

  // NOTE: Used for debugging
  //
  // SDL_Rect rect = {player->x - ((float)player->w / 2),
  //                  player->y - ((float)player->h / 2), player->w,
  //                  player->h};
  // SDL_SetRenderDrawColor(game->renderer, 100, 255, 80, 100);
  // SDL_RenderFillRect(game->renderer, &rect);

  int attacking = player->attack_interval != -1.0f;
  if (player->animation_timer >= 0.12f) {
    player->animation_timer = 0.0f;
    // if attacking, put hit frames
    // else if moving, put run frarmes
    // else put idle frames
    int frames = attacking        ? PLAYER_HIT_FRAMES
                 : player->moving ? PLAYER_RUN_FRAMES
                                  : PLAYER_IDLE_FRAMES;
    player->cur_frame = (player->cur_frame + 1) % frames;

    // if player is attacking
    if (player->attack_interval >= PLAYER_ATTACK_INTERVAL)
      player->attack_interval = -1.0f;
  }
  SDL_Rect src = {PLAYER_FRAME_SIZE * player->cur_frame, 0, PLAYER_FRAME_SIZE,
                  PLAYER_FRAME_SIZE};
  SDL_Rect dst = {player->pos.x - ((float)PLAYER_FRAME_SIZE / 2),
                  player->pos.y - ((float)PLAYER_FRAME_SIZE / 2),
                  PLAYER_FRAME_SIZE, PLAYER_FRAME_SIZE};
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
  render_player_health_bar(game);
  int t_w, t_h;
  TTF_SizeUTF8(window->h1_font, game->vars.level, &t_w, NULL);
  int t_pad = 10;
  render_text(window->h1_font, game, game->vars.level,
              game->window_width - t_w - t_pad, t_pad,
              (SDL_Color){255, 255, 255, 255});

  TTF_SizeUTF8(window->h1_font, game->vars.score, &t_w, &t_h);
  render_text(window->h1_font, game, game->vars.score,
              game->window_width - t_w - t_pad, t_pad * 2 + t_h,
              (SDL_Color){255, 255, 255, 255});
}

void init_skeleton(Game *game, Enemy *skeleton) {
  skeleton->dim.h = 28;
  skeleton->dim.w = 16;
  skeleton->type = SKELETON;
  skeleton->damage = 10;
  skeleton->health = 40;
  skeleton->speed = 50.0f;
  skeleton->detect_radius = 400;
  skeleton->animation_timer = .0f;
  skeleton->attack_interval = 1.0f;
  skeleton->cur_frame = 0;
  // TODO : make sure skeleton isn't generated right beside the player
  // i.e, Create a restrictive boundary around the player where slime cannot
  // be spawned
  skeleton->pos.x = get_random(game->window_width - skeleton->dim.w);
  skeleton->pos.y = get_random(game->window_height - skeleton->dim.h);
  skeleton->is_dead = 0;
}

void render_enemy(Game *game, Enemy *enemy) {
  // NOTE: For debugging
  //
  // SDL_Rect rect = {skeleton->x - ((float)skeleton->w / 2),
  //                  skeleton->y - ((float)skeleton->h / 2), skeleton->w,
  //                  skeleton->h};
  // SDL_SetRenderDrawColor(game->renderer, 255, 100, 0, 255);
  // SDL_RenderFillRect(game->renderer, &rect);

  int is_dead = enemy->health <= 0;
  if (is_dead && !enemy->is_dead) {
    enemy->is_dead = 1;
    game->score += get_score_for(enemy->type);
    if (game->score > game->vars.high_score) {
      game->vars.high_score = game->score;
      set_high_score(game->score);
    }
    sprintf(game->vars.score, "Score: %lu", game->score);
  }

  if (enemy->animation_timer >= 0.12f) {
    enemy->animation_timer = 0.0f;

    if (is_dead && enemy->cur_frame >= SKELETON_DEATH_FRAMES - 1)
      remove_enemy(&game->enemies, enemy->id);

    int frames = is_dead         ? SKELETON_DEATH_FRAMES
                 : enemy->moving ? game->textures.skeleton.run_dims.w /
                                       game->textures.skeleton.run_dims.h
                                 : game->textures.skeleton.idle_dims.w /
                                       game->textures.skeleton.idle_dims.h;
    enemy->cur_frame = (enemy->cur_frame + 1) % frames;
  }

  int frame_size = enemy->moving ? game->textures.skeleton.run_dims.h
                                 : game->textures.skeleton.idle_dims.h;

  int dst_y = enemy->moving | is_dead ? frame_size * 0.75 : frame_size / 2.0f;

  SDL_Rect src = (SDL_Rect){frame_size * enemy->cur_frame, 0, frame_size,
                            frame_size},
           dst =
               (SDL_Rect){(int)(enemy->pos.x - (float)frame_size / 2),
                          (int)(enemy->pos.y - dst_y), frame_size, frame_size};
  SDL_Texture *t = is_dead         ? game->textures.skeleton.death
                   : enemy->moving ? game->textures.skeleton.run
                                   : game->textures.skeleton.idle;
  if (enemy->direction == 1)
    SDL_RenderCopyEx(game->renderer, t, &src, &dst, 0.0, NULL,
                     SDL_FLIP_HORIZONTAL);
  else
    SDL_RenderCopy(game->renderer, t, &src, &dst);

  render_mob_health_bar(game, enemy);
}

void render_mob_health_bar(Game *game, Enemy *enemy) {
  int bar_width = 38, bar_height = 6;
  int bar_padding = 5;
  int bar_x = enemy->pos.x - (bar_width / 2.0f),
      bar_y = enemy->pos.y - (enemy->dim.h / 2.0f) - (bar_height + bar_padding);
  SDL_Rect border = {bar_x, bar_y, bar_width, bar_height};
  SDL_SetRenderDrawColor(game->renderer, 150, 150, 150, 255);
  SDL_RenderDrawRect(game->renderer, &border);
  // Change SKELETON_FULL_HEALTH to health per enemy type
  float health_w = bar_width * ((float)enemy->health / SKELETON_FULL_HEALTH);
  SDL_Rect health_rect = {bar_x, bar_y, health_w, bar_height};
  SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
  SDL_RenderFillRect(game->renderer, &health_rect);
}

void generate_mobs(Game *game) {
  int limit = (game->level * 5);
  int total = get_random(limit) + game->level;
  Enemy enemy;
  for (int i = 0; i < total; i++) {
    init_skeleton(game, &enemy);
    add_enemy(&game->enemies, enemy);
  }
}

void run_mob_logic(Window *window, Game *game, Enemy *enemy) {
  Player *player = &game->player;
  // logic handle_render
  float enemy_w_half = enemy->dim.w / 2.0f;
  float enemy_h_half = enemy->dim.h / 2.0f;
  float player_w_half = player->dim.w / 2.0f;
  float player_h_half = player->dim.h / 2.0f;
  // checks if the mob is within the player's range.
  // If so reduce damage
  if (enemy->pos.x + enemy_w_half > player->pos.x - player_w_half &&
      enemy->pos.x - enemy_w_half < player->pos.x + player_w_half &&
      enemy->pos.y + enemy_h_half > player->pos.y - player_h_half &&
      enemy->pos.y - enemy_h_half < player->pos.y + player_h_half &&
      enemy->attack_interval <= 0.0f) {
    player->health -= enemy->damage;
    enemy->attack_interval = 1.0f;
    if (player->health <= 0.0f)
      window->state = GAME_OVER;
  }

  if (player->attack_interval == 0.0f &&
      player->pos.x + player->attack_radius >= enemy->pos.x - enemy_w_half &&
      player->pos.x - player->attack_radius <= enemy->pos.x + enemy_w_half &&
      player->pos.y + player->attack_radius >= enemy->pos.y - enemy_h_half &&
      player->pos.y - player->attack_radius <= enemy->pos.y + enemy_h_half) {
    enemy->health -= player->damage;
  }
  for (size_t i = 0; i < game->enemies.count; i++) {
    Enemy *neighbor = &game->enemies.enemy[i];
    if (enemy->id == neighbor->id || enemy->id <= neighbor->id)
      continue;
    int neighbor_w_half = neighbor->dim.w / 2.0f,
        neighbor_h_half = neighbor->dim.h / 2.0f;

    float dx = enemy->pos.x - neighbor->pos.x,
          dy = enemy->pos.y - neighbor->pos.y;
    float overlap_x = enemy_w_half + neighbor_w_half - fabsf(dx),
          overlap_y = enemy_h_half + neighbor_h_half - fabsf(dy);
    if (overlap_x <= 0 || overlap_y <= 0)
      continue;
    if (overlap_x < overlap_y) {
      float push = overlap_x / 2;
      if (dx > 0) {
        enemy->pos.x += push;
        neighbor->pos.x -= push;
      } else {
        enemy->pos.x -= push;
        neighbor->pos.x += push;
      }
    } else {
      float push = overlap_y / 2;
      if (dy > 0) {
        enemy->pos.y += push;
        neighbor->pos.y -= push;
      } else {
        enemy->pos.y -= push;
        neighbor->pos.y += push;
      }
    }
  }
}
