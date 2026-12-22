#include "game.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
void init_button(Game *game, Button *button, char *text) {
  button->text = text;
  button->w = 200;
  button->h = 30;
  button->background = (SDL_Color){200, 200, 200, 255};
  button->foreground = (SDL_Color){50, 50, 50, 255};
  button->border_color = (SDL_Color){50, 50, 50, 0};
  button->x = game->window_width / 2.0;
  button->y = game->window_height / 2.0f;
  button->border_width = 2;
}

void render_button(Window *window, Game *game, Button *button) {
  Dims text_dim;
  TTF_SizeUTF8(window->button_font, button->text, &text_dim.w, &text_dim.h);

  // simulating hover
  if (game->event.motion.x > button->x &&
      game->event.motion.x < button->x + button->w &&
      game->event.motion.y > button->y &&
      game->event.motion.y < button->y + button->h) {
    SDL_Rect border = {button->x - button->border_width,
                       button->y - button->border_width,
                       button->w + (button->border_width * 2),
                       button->h + (button->border_width * 2)};
    SDL_SetRenderDrawColor(game->renderer, button->border_color.r,
                           button->border_color.g, button->border_color.b,
                           button->border_color.a);
    SDL_RenderFillRect(game->renderer, &border);
    // simulating click
    if (game->event.type == SDL_MOUSEBUTTONDOWN)
      switch (button->type) {
      case PLAY:
        window->state = GAME_PLAYING;
        break;
      case TRY_AGAIN:
        game->running = 0;
        window->state = GAME_RESTART;
        break;
      }
  }

  SDL_Rect background = {button->x, button->y, button->w, button->h};
  SDL_SetRenderDrawColor(game->renderer, button->background.r,
                         button->background.g, button->background.b,
                         button->background.a);
  SDL_RenderFillRect(game->renderer, &background);
  render_text(window->button_font, game, button->text,
              button->x + ((button->w - text_dim.w) / 2.0f),
              button->y + ((button->h - text_dim.h) / 2.0f),
              button->foreground);
}
