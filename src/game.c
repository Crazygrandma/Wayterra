#include "game_anim.h"
#include "game_world.h"
#include "physics.h"
#include <stdbool.h>
#include <time.h>
#include <wlr/util/log.h>

static double get_time(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

void game_init(wayterra_game_t *game) {
  *game = (wayterra_game_t){0};

  game->last_time = get_time();
  game->movement_mode = true;
  game->grounded = false;

  game_world_init(game);
}

void game_update(wayterra_game_t *game, float delta_time) {
  if (!game) {
    return;
  }

  game->timer += delta_time;

  // Reset movement delta
  game->movement_dx = 0.0f;
  game->movement_dy = 0.0f;

  animation_system_update(game, delta_time);
  physics_system_update(game, delta_time);
}
