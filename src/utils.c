#include "utils.h"
#include "game.h"
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_timer.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
float get_time_per_frame(Uint64 *previous_time) {
  Uint64 current_time = SDL_GetPerformanceCounter();
  float res = (float)((double)(current_time - *previous_time) /
                      (double)SDL_GetPerformanceFrequency());
  *previous_time = current_time;
  return res;
}

int get_random(int limit) { return rand() % limit + 1; }

int get_save_path(char *path, size_t size) {
#ifdef _WIN32
  const char *home = getenv("USERPROFILE");
#else
  const char *home = getenv("HOME");
#endif
  if (!home)
    return -1;
#ifdef _WIN32
  const char *separator = "\\";
#else
  const char *separator = "/";
#endif
  int written = snprintf(path, size, "%s%s%s", home, separator, SCORE_FILE);
  return written < 0 || (size_t)written >= size ? -1 : 0;
}

static int reserve_enemies(Enemies *enemies) {
  if (enemies->count < enemies->capacity)
    return 0;
  size_t new_capacity = enemies->capacity ? enemies->capacity * 2 : 16;
  Enemy *temp = realloc(enemies->enemy, new_capacity * sizeof(Enemy));
  if (!temp)
    return 1;
  enemies->enemy = temp;
  enemies->capacity = new_capacity;
  return 0;
}

int init_enemies(Enemies *enemies) {
  enemies->count = 0;
  enemies->capacity = 16;
  enemies->enemy = malloc(enemies->capacity * sizeof(Enemy));
  enemies->next_id = 1;
  if (!enemies->enemy) {
    perror("Enemy Malloc\n");
    return 1;
  }
  return 0;
}

uint64_t add_enemy(Enemies *enemies, Enemy enemy) {
  if (reserve_enemies(enemies)) {
    perror("Skeleton Realloc\n");
    return 1;
  }
  enemy.id = enemies->next_id++;
  enemies->enemy[enemies->count++] = enemy;
  return enemy.id;
}

int remove_enemy(Enemies *enemies, uint64_t id) {
  for (size_t i = 0; i < enemies->count; i++) {
    Enemy enemy = enemies->enemy[i];
    if (enemy.id != id)
      continue;
    enemies->enemy[i] = enemies->enemy[--enemies->count];
    return 0;
  }
  // Not found
  return 1;
}

void destroy_enemies(Enemies *enemies) {
  free(enemies->enemy);
  *enemies = (Enemies){0};
}

Uint64 get_high_score(void) {
  const char *home = getenv("HOME");
  if (!home)
    return 0;
  char path[512];
  if (!get_save_path(path, sizeof(path)))
    return 1;
  FILE *f = fopen(path, "r");
  if (!f) {
    f = fopen(path, "w");
    if (!f)
      return 0;
    fprintf(f, "0\n");
    fclose(f);
    return 0;
  }
  int score = 0;
  if (fscanf(f, "%d", &score) != 1)
    score = 0;
  fclose(f);
  return score;
}

int set_high_score(Uint64 score) {
  char path[512];
  get_save_path(path, sizeof(path));
  FILE *f = fopen(path, "w");
  if (!f)
    return -1;
  fprintf(f, "%lu\n", score);
  fclose(f);
  return 0;
}

int get_score_for(EnemyType type) {
  switch (type) {
  case SKELETON:
    return 1;
  case ORC:
    return 2;
  }
  return 1;
}
