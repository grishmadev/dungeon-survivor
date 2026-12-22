#ifndef GAME_H
#define GAME_H
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <stdint.h>
#define WINDOW_TITLE "Dungeon Survivor"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define TILE_HEIGHT 32
#define TILE_WIDTH 32
#define PLAYER_IDLE_FRAMES 4
#define PLAYER_HIT_FRAMES 4
#define PLAYER_RUN_FRAMES 6
#define PLAYER_FRAME_SIZE 64
#define PLAYER_ATTACK_INTERVAL 0.5f
#define SKELETON_FULL_HEALTH 40
#define SKELETON_DEATH_FRAMES 8

typedef struct {
  /// Hiehgt of the element
  int w,
      /// Width of the element
      h;
} Dims;

typedef enum {
  /// Shows Game Menu State
  GAME_MENU,
  /// Game Playing Stat8
  GAME_PLAYING,
  /// Game Paused State
  GAME_PAUSED,
  /// Game Over State
  GAME_OVER,
  /// Game Start state
  GAME_START,
  /// Game restart
  GAME_RESTART,
} GameState;

typedef enum { PLAY, TRY_AGAIN } ButtonType;

typedef struct {
  int x, y;
  int w, h;
  char *text;
  ButtonType type;
  SDL_Color foreground;
  SDL_Color background;
  SDL_Color border_color;
  int border_width;
} Button;

typedef struct {
  GameState state;
  /// Heading font
  TTF_Font *h1_font;
  TTF_Font *button_font;
} Window;

typedef struct {
  SDL_Texture *idle_down;
  SDL_Texture *idle_side;
  SDL_Texture *idle_up;
  SDL_Texture *run_down;
  SDL_Texture *run_side;
  SDL_Texture *run_up;
  SDL_Texture *hit_down;
  SDL_Texture *hit_side;
  SDL_Texture *hit_up;
} PlayerTextures;

typedef struct {
  SDL_Texture *idle;
  SDL_Texture *run;
  SDL_Texture *death;
  Dims idle_dims;
  Dims run_dims;
  Dims death_dims;
} SkeletonTextures;

typedef struct {
  PlayerTextures player;
  SkeletonTextures skeleton;
} Textures;

typedef struct {
  Button play_button;
} Components;

/// Directions on player facing side
typedef struct {
  /// Indicating which side the player is facing
  /// -1 = down/left
  /// 0 = none
  /// 1 = up/right
  ///
  /// NOTE: only `x` can be 0 as the player will be facing down directly, but
  /// not both `x = 0` & `y = 0` then player will have nothing to face toward
  int y, x;
} Directions;

/// Player Sprite
typedef struct {
  /// Player's horizontal position
  float x;
  /// Player's vertical position
  float y;
  /// Player's horizontal hitbox
  int w,
      /// Player's vertical hitbox
      h;
  /// Speed of Player's movement
  float speed;
  /// Player's health
  int health;
  /// Attack interval
  /// -1 = Not attacked, can attack freely.
  /// 0 = Attacked, Cannot attack for `PLAYER_ATTACK_INTERVAL`.
  /// <= PLAYER_ATTACK_INTERVAL, attack cooldown finished, back to -1.
  float attack_interval;
  /// Deals with damage
  int damage;
  /// Timeline for animation frames
  float animation_timer;
  /// Current frames in the texture
  int cur_frame;
  /// Boolean for moving or not
  /// 0 = idle
  /// 1 = moving
  int moving;
  /// Directions that the player is facing
  Directions direction;
  /// Player's minimum attack radius needed for attacking mobs
  /// measured in pixels
  float attack_radius;
} Player;

/// Enemy Types
typedef enum { SKELETON, ORC } EnemyType;

/// Skeleton Sprite
typedef struct {
  /// Enemy's unique id for identification
  uint64_t id;
  /// Type of enemy
  EnemyType type;
  /// Skeleton's horizontal position
  float x,
      /// Skeleton's vertical position
      y;
  /// Player's horizontal hitbox
  int w,
      /// Player's vertical hitbox
      h;
  /// Speed of Sprite's movement
  float speed;
  /// Skeleton's health
  int health;
  /// Deals with damage
  int damage;
  /// Attack Interval
  float attack_interval;
  /// Radius around which the Skeleton runs to player
  int detect_radius;
  /// Current Frame Number
  int cur_frame;
  /// Boolean of is moving
  int moving;
  /// Directions on skeleton's facing side
  int direction;
  /// Skeleton's animation timer for deciding animtion frames
  float animation_timer;
} Enemy;

typedef struct {
  uint64_t next_id;
  Enemy *enemy;
  size_t count;
  size_t capacity;
} Enemies;

typedef struct {
  char level[64];
} UIVars;

/// Game Struct for global properties
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Event event;
  UIVars vars;
  /// Current game level
  uint64_t level;
  /// Player
  Player player;
  /// States if game is running or not.
  /// 1 = Running
  /// 0 = Stopped
  int running;
  /// Height of the window
  int window_height;
  /// Width of the window
  int window_width;
  /// Components
  Components components;
  /// Sprite Textures
  Textures textures;
  /// Enemies
  Enemies enemies;
} Game;

int window_init(Window *window, Game *game);
int sdl_init(Game *game, Window *window);
void game_cleanup(Game *game);
void setup_screen(Game *game);
void render_floor(Game *game);
void handle_render(Window *window, Game *game);
void render_game_menu(Window *window, Game *game, Button *button);
void render_game_over(Window *window, Game *game);
void render_game_paused(Window *window, Game *game);
void render_text(TTF_Font *font, Game *game, const char *text, int x, int y,
                 SDL_Color color);

// Player functions
void init_player(Game *game);
void render_player(Window *window, Game *game);

// Mob functions
void init_skeleton(Game *game, Enemy *skeleton);
void render_enemy(Game *game, Enemy *skeleton);
void render_mob_health_bar(Game *game, Enemy *enemy);
void generate_mobs(Game *game);
void run_mob_logic(Window *window, Game *game, Enemy *enemy);

void init_button(Game *game, Button *button, char *text);
void render_button(Window *window, Game *game, Button *button);
#endif
