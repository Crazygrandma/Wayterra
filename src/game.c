#include "game_anim.h"
#include "game_map.h"
#include "game_scene.h"
#include "game_world.h"
#include "math.h"
#include <game_internal.h>
#include <stdio.h>
#include <time.h>
#include <wlr/util/log.h>

static double get_time(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

#define PLAYER_SPEED 100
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

  // Start cryopod animation after 3 seconds
  if (game->timer >= 3.0f && !game->cryopod_animation_started) {
    game->cryopod_animation_started = true;

    component_t *component =
        game_object_get_component(game->cryopod, COMPONENT_ANIMATION);

    if (component) {
      component->data.animation.params.enabled = true;
    }
  }

  // Reset movement delta
  game->movement_dx = 0.0f;
  game->movement_dy = 0.0f;

  animation_system_update(game, delta_time);

  if (!game->player) {
    return;
  }

  component_t *component =
      game_object_get_component(game->player, COMPONENT_TRANSFORM);

  if (!component) {
    return;
  }

  transform_component_t *transform = &component->data.transform;

  float previous_x = transform->x;
  float previous_y = transform->y;

  int tileX = (int)floorf(transform->x / TILE_SIZE);
  int tileY = MAP_HEIGHT - 1 - (int)floorf(transform->y / TILE_SIZE);

  if (tilemap_is_solid(&game->mapdata, tileX, tileY)) {
    printf("Player is inside solid tile (%d, %d)\n", tileX, tileY);
  }
  // Horizontal movement
  if (game->move_right)
    transform->x += PLAYER_SPEED * delta_time;

  if (game->move_left)
    transform->x -= PLAYER_SPEED * delta_time;

  if (game->move_up)
    transform->y += PLAYER_SPEED * delta_time;

  if (game->move_down)
    transform->y -= PLAYER_SPEED * delta_time;

  // Calculate actual movement
  game->movement_dx = transform->x - previous_x;
  game->movement_dy = transform->y - previous_y;
}
