#include "utils.h"
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_timer.h>
#include <stdlib.h>
#include <time.h>
float get_time_per_frame(Uint64 *previous_time) {
  Uint64 current_time = SDL_GetPerformanceCounter();
  float res = (float)((double)(current_time - *previous_time) /
                      (double)SDL_GetPerformanceFrequency());
  *previous_time = current_time;
  return res;
}

int get_random(int limit) {
  srand(time(NULL));
  return rand() % limit + 1;
}
