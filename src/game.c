#include "config.h"
#include "game_world.h"
#include <time.h>
#include <wlr/util/log.h>

static double get_time(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

// static void resolve_tile_collision(animated_sprite_t *player, float
// tile_left,
//                                    float tile_right, float tile_bottom,
//                                    float tile_top, float *next_x, float
//                                    *next_y, float velocity_x, float
//                                    velocity_y) {
//   float width = player->transform.width;
//   float height = player->transform.height;
//
//   // Horizontal collision
//   if (*next_x < tile_right && *next_x + width > tile_left &&
//       player->transform.y < tile_top &&
//       player->transform.y + height > tile_bottom) {
//
//     if (velocity_x > 0.0f) {
//       *next_x = tile_left - width;
//     } else if (velocity_x < 0.0f) {
//       *next_x = tile_right;
//     }
//   }
//
//   // Vertical collision
//   if (*next_x < tile_right && *next_x + width > tile_left &&
//       *next_y < tile_top && *next_y + height > tile_bottom) {
//
//     if (velocity_y > 0.0f) {
//       *next_y = tile_bottom - height;
//     } else if (velocity_y < 0.0f) {
//       *next_y = tile_top;
//     }
//   }
// }

void game_init(wayterra_game_t *game) {
  *game = (wayterra_game_t){0};

  game->last_time = get_time();
  game->movement_mode = true;
  game->grounded = false;

  game_world_init(game);
}

void game_update(wayterra_game_t *game, float delta_time) {
  // if (game == NULL || game->player == NULL) {
  //   return;
  // }
  //
  // game->timer += delta_time;
  //
  // // Horizontal movement
  // if (game->move_right)
  //   game->player->x += PLAYER_SPEED * delta_time;
  //
  // if (game->move_left)
  //   game->player->x -= PLAYER_SPEED * delta_time;
  //
  // // Vertical movement
  // if (game->move_up)
  //   game->player->y += PLAYER_SPEED * delta_time;
  //
  // if (game->move_down)
  //   game->player->y -= PLAYER_SPEED * delta_time;
  //
  // // Get player tile boundaries
  // int left = world_to_tile(game->player->transform.x);
  // int right = world_to_tile(game->player->transform.x +
  //                           game->player->transform.width - 1);
  //
  // int top = world_to_tile(game->player->transform.y);
  // int bottom = world_to_tile(game->player->transform.y +
  //                            game->player->transform.height - 1);

  // // Print occupied tiles
  // for (int y = top; y <= bottom; y++) {
  //   for (int x = left; x <= right; x++) {
  //     tile_type_t tile = get_tile(&game->map, x, y);
  //
  //     printf("Tile [%d, %d]: %d\n", x, y, tile);
  //   }
  // }
}
