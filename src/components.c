#include "game.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
void init_button(Game *game, Button *button, char *text) {
  button->text = text;
  button->dim.w = 200;
  button->dim.h = 30;
  button->background = (SDL_Color){200, 200, 200, 255};
  button->foreground = (SDL_Color){50, 50, 50, 255};
  button->border_color = (SDL_Color){50, 50, 50, 0};
  button->pos.x = game->window_width / 2.0;
  button->pos.y = game->window_height / 2.0f;
  button->border_width = 2;
}

void render_button(Window *window, Game *game, Button *button) {
  Dims text_dim;
  TTF_SizeUTF8(window->button_font, button->text, &text_dim.w, &text_dim.h);

  // simulating hover
  if (game->event.motion.x > button->pos.x &&
      game->event.motion.x < button->pos.x + button->dim.w &&
      game->event.motion.y > button->pos.y &&
      game->event.motion.y < button->pos.y + button->dim.h) {
    SDL_Rect border = {button->pos.x - button->border_width,
                       button->pos.y - button->border_width,
                       button->dim.w + (button->border_width * 2),
                       button->dim.h + (button->border_width * 2)};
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

  SDL_Rect background = {button->pos.x, button->pos.y, button->dim.w,
                         button->dim.h};
  SDL_SetRenderDrawColor(game->renderer, button->background.r,
                         button->background.g, button->background.b,
                         button->background.a);
  SDL_RenderFillRect(game->renderer, &background);
  render_text(window->button_font, game, button->text,
              button->pos.x + ((button->dim.w - text_dim.w) / 2.0f),
              button->pos.y + ((button->dim.h - text_dim.h) / 2.0f),
              button->foreground);
}
