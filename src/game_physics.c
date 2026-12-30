#include "config.h"
#include "game_map.h"
#include "game_scene.h"
#include "math.h"
#include "physics.h"

#include <game_internal.h>
void physics_system_update(wayterra_game_t *game, float delta_time) {

  if (!game || !game->player) {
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

  // Calculate movement
  float dx = 0.0f;
  float dy = -GRAVITY_SPEED * delta_time;

  if (game->move_right)
    dx += PLAYER_SPEED * delta_time;

  if (game->move_left)
    dx -= PLAYER_SPEED * delta_time;

  if (game->move_up && game->grounded)
    dy += 40.0f; // JUMP

  float next_x = transform->x + dx;
  float next_y = transform->y + dy;

  game->grounded = false;

  // =====================================================
  // HORIZONTAL COLLISION
  // =====================================================

  if (dx != 0.0f) {
    int min_tile_x = (int)floorf(next_x / TILE_SIZE);
    int max_tile_x =
        (int)floorf((next_x + transform->width - 0.001f) / TILE_SIZE);

    int min_tile_y = (int)floorf(transform->y / TILE_SIZE);
    int max_tile_y =
        (int)floorf((transform->y + transform->height - 0.001f) / TILE_SIZE);

    for (int ty = min_tile_y; ty <= max_tile_y; ty++) {
      for (int tx = min_tile_x; tx <= max_tile_x; tx++) {

        bool solid = tx < 0 || tx >= MAP_WIDTH || ty < 0 || ty >= MAP_HEIGHT;

        if (!solid) {
          int storage_y = MAP_HEIGHT - 1 - ty;
          solid = tilemap_is_solid(&game->mapdata, tx, storage_y);
        }

        if (!solid)
          continue;

        if (dx > 0.0f) {
          float tile_left = tx * TILE_SIZE;
          float allowed_x = tile_left - transform->width;

          if (next_x > allowed_x)
            next_x = allowed_x;
        } else {
          float tile_right = (tx + 1) * TILE_SIZE;

          if (next_x < tile_right)
            next_x = tile_right;
        }
      }
    }
  }

  transform->x = next_x;

  // =====================================================
  // VERTICAL COLLISION
  // =====================================================

  if (dy != 0.0f) {
    int min_tile_x = (int)floorf(transform->x / TILE_SIZE);
    int max_tile_x =
        (int)floorf((transform->x + transform->width - 0.001f) / TILE_SIZE);

    int min_tile_y = (int)floorf(next_y / TILE_SIZE);
    int max_tile_y =
        (int)floorf((next_y + transform->height - 0.001f) / TILE_SIZE);

    for (int ty = min_tile_y; ty <= max_tile_y; ty++) {
      for (int tx = min_tile_x; tx <= max_tile_x; tx++) {

        bool solid = tx < 0 || tx >= MAP_WIDTH || ty < 0 || ty >= MAP_HEIGHT;

        if (!solid) {
          int storage_y = MAP_HEIGHT - 1 - ty;
          solid = tilemap_is_solid(&game->mapdata, tx, storage_y);
        }

        if (!solid)
          continue;

        if (dy > 0.0f) {
          float tile_bottom = ty * TILE_SIZE;
          float allowed_y = tile_bottom - transform->height;

          if (next_y > allowed_y)
            next_y = allowed_y;
        } else {
          float tile_top = (ty + 1) * TILE_SIZE;

          if (next_y < tile_top) {
            next_y = tile_top;
            game->grounded = true;
          }
        }
      }
    }
  }

  transform->y = next_y;

  // =====================================================
  // ACTUAL MOVEMENT
  // =====================================================

  game->movement_dx = transform->x - previous_x;
  game->movement_dy = transform->y - previous_y;
}
