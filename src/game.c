#include "config.h"
#include "game_objects.h"
#include "game_world.h"
#include <time.h>
#include <wlr/util/log.h>

static double get_time(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

static void resolve_tile_collision(animated_sprite_t *player, float tile_left,
                                   float tile_right, float tile_bottom,
                                   float tile_top, float *next_x, float *next_y,
                                   float velocity_x, float velocity_y) {
  float width = player->transform.width;
  float height = player->transform.height;

  // Horizontal collision
  if (*next_x < tile_right && *next_x + width > tile_left &&
      player->transform.y < tile_top &&
      player->transform.y + height > tile_bottom) {

    if (velocity_x > 0.0f) {
      *next_x = tile_left - width;
    } else if (velocity_x < 0.0f) {
      *next_x = tile_right;
    }
  }

  // Vertical collision
  if (*next_x < tile_right && *next_x + width > tile_left &&
      *next_y < tile_top && *next_y + height > tile_bottom) {

    if (velocity_y > 0.0f) {
      *next_y = tile_bottom - height;
    } else if (velocity_y < 0.0f) {
      *next_y = tile_top;
    }
  }
}

void game_init(wayterra_game_t *game) {
  *game = (wayterra_game_t){0};

  game->last_time = get_time();
  game->movement_mode = true;
  game->cameraZoom = 6.0f;
  game->grounded = false;

  game_world_init(game);
}

void game_update(wayterra_game_t *game, float delta_time) {
  if (game == NULL) {
    return;
  }

  game->timer += delta_time;

  if (game->player == NULL) {
    return;
  }

  // Horizontal movement
  game->velocity_x = 0.0f;

  if (game->move_right)
    game->velocity_x += PLAYER_SPEED;
  if (game->move_left)
    game->velocity_x -= PLAYER_SPEED;

  // Apply gravity
  game->velocity_y -= GRAVITY * delta_time;

  // Vertical input (temporary until jumping is implemented)

  if (game->move_up && game->grounded) {
    game->velocity_y = JUMP_FORCE;
  }
  if (game->move_down)
    game->velocity_y -= PLAYER_SPEED * delta_time;

  // Update position
  game->player->transform.x += game->velocity_x * delta_time;
  game->player->transform.y += game->velocity_y * delta_time;

  // Floor collision
  if (game->player->transform.y <= FLOOR_Y) {
    game->player->transform.y = FLOOR_Y;
    game->velocity_y = 0.0f;
    game->grounded = true;
  } else {
    game->grounded = false;
  }
}
