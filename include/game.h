#ifndef GAME_H
#define GAME_H
#include <SDL2/SDL_events.h>
#define WINDOW_TITLE "Dungeon Survivor"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define TILE_HEIGHT 32
#define TILE_WIDTH 32

#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Event event;
  int running;
  int window_height;
  int window_width;
} Game;

typedef struct {
  int x;
  int y;
  int width;
  int height;
  float speed;
} Player;

int sdl_initialize(Game *game);
void game_cleanup(Game *game);
void setup_screen(Game *game);
void render_floor(Game *game);
void player_init(Game *game, Player *player);
void render_player(Game *game, Player *player);

#endif
