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

/// Game Struct for global properties
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Event event;
  /// States if game is running or not.
  /// 1 = Running
  /// 0 = Stopped
  int running;
  /// Height of the window
  int window_height;
  /// Width of the window
  int window_width;
} Game;

/// Player Sprite
typedef struct {
  /// Player's horizontal position
  float x;
  /// Player's vertical position
  float y;
  /// Player's horizontal hitbox
  int width;
  /// Player's vertical hitbox
  int height;
  /// Speed of Player's movement
  float speed;
  /// Slime's health
  int health;
} Player;

/// Slime Sprite
typedef struct {
  /// Slime's horizontal position
  float x;
  /// Slime's vertical position
  float y;
  /// Player's horizontal hitbox
  int width;
  /// Player's vertical hitbox
  int height;
  /// Speed of Sprite's movement
  float speed;
  /// Slime's health
  int health;
  /// Deals with damage
  int damage;
  /// Radius around which the slime runs to player
  int detect_radius;
} Slime;

int sdl_initialize(Game *game);
void game_cleanup(Game *game);
void setup_screen(Game *game);
void render_floor(Game *game);
void handle_render(Game *game, Player *player, Slime *slime);

// Player functions
void init_player(Game *game, Player *player);
void render_player(Game *game, Player *player);

// Slime functions
void init_slime(Game *game, Slime *slime);
void render_slime(Game *game, Slime *slime);

#endif
