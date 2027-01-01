#include "config.h"
#include "game_anim.h"
#include "game_map.h"
#include "game_scene.h"
#include "math.h"
#include "physics.h"

#include <game_internal.h>
void physics_system_update(wayterra_game_t *game, float delta_time) {
  if (!game) {
    return;
  }

  for (size_t i = 0; i < game->scene.count; i++) {
    game_object_t *object = &game->scene.objects[i];

    component_t *transform_component =
        game_object_get_component(object, COMPONENT_TRANSFORM);

    component_t *collider_component =
        game_object_get_component(object, COMPONENT_COLLIDER);

    component_t *physics_component =
        game_object_get_component(object, COMPONENT_PHYSICS);

    if (!transform_component || !collider_component || !physics_component) {
      continue;
    }

    transform_component_t *transform = &transform_component->data.transform;

    collider_component_t *collider = &collider_component->data.collider;

    physics_component_t *physics = &physics_component->data.physics;

    if (!collider->enabled || !physics->enabled) {
      continue;
    }

    // If object is player make it controllable

    if (object == game->player) {
      if (game->move_right)
        physics->velocity_x = PLAYER_SPEED;
      else if (game->move_left)
        physics->velocity_x = -PLAYER_SPEED;
      else
        physics->velocity_x = 0.0f;

      if (game->move_up && physics->grounded) {
        physics->velocity_y = JUMP_FORCE;
        physics->grounded = false;
      }
    }

    float previous_x = transform->x;
    float previous_y = transform->y;

    // Apply gravity only when not grounded
    if (physics->use_gravity && !physics->grounded) {
      physics->velocity_y -= GRAVITY_SPEED * delta_time;
    }

    // Calculate displacement
    float dx = physics->velocity_x * delta_time;
    float dy = physics->velocity_y * delta_time;

    float next_x = transform->x + dx;
    float next_y = transform->y + dy;

    if (dx != 0.0f) {
      int min_tile_x = (int)floorf((next_x + collider->x) / TILE_SIZE);

      int max_tile_x = (int)floorf(
          (next_x + collider->x + collider->width - 0.001f) / TILE_SIZE);

      int min_tile_y = (int)floorf((transform->y + collider->y) / TILE_SIZE);

      int max_tile_y = (int)floorf(
          (transform->y + collider->y + collider->height - 0.001f) / TILE_SIZE);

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
            float allowed_x = tile_left - collider->x - collider->width;

            if (next_x > allowed_x) {
              next_x = allowed_x;
              physics->velocity_x = 0.0f;
            }
          } else {
            float tile_right = (tx + 1) * TILE_SIZE;
            float allowed_x = tile_right - collider->x;

            if (next_x < allowed_x) {
              next_x = allowed_x;
              physics->velocity_x = 0.0f;
            }
          }
        }
      }
    }

    if (dy != 0.0f) {
      int min_tile_x = (int)floorf((transform->x + collider->x) / TILE_SIZE);

      int max_tile_x = (int)floorf(
          (transform->x + collider->x + collider->width - 0.001f) / TILE_SIZE);

      int min_tile_y = (int)floorf((next_y + collider->y) / TILE_SIZE);

      int max_tile_y = (int)floorf(
          (next_y + collider->y + collider->height - 0.001f) / TILE_SIZE);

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
            float allowed_y = tile_bottom - collider->y - collider->height;

            if (next_y > allowed_y) {
              next_y = allowed_y;
              physics->velocity_y = 0.0f;
            }
          } else {
            float tile_top = (ty + 1) * TILE_SIZE;
            float allowed_y = tile_top - collider->y;

            if (next_y < allowed_y) {
              next_y = allowed_y;
              physics->velocity_y = 0.0f;
              physics->grounded = true;
            }
          }
        }
      }
    }

    transform->y = next_y;
    transform->x = next_x;

    if (object == game->player) {
      game->movement_dx = transform->x - previous_x;
      game->movement_dy = transform->y - previous_y;
    }
  }
}
