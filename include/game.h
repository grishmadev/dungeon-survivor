#ifndef GAME_H
#define GAME_H
#include <SDL2/SDL_events.h>
#define WINDOW_TITLE "Dungeon Survivor"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Surface *surface;
  SDL_Event *event;
} Game;

int sdl_initialize(Game *game);
void game_cleanup(Game *game);
void draw_screen(Game *game);

#endif
