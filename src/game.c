#include "game_anim.h"
#include "game_scene.h"
#include "game_world.h"
#include <game_internal.h>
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
  if (game == NULL) {
    return;
  }

  game->timer += delta_time;

  // TODO: refactor into animation system
  component_t *transform =
      game_object_get_component(game->player, COMPONENT_TRANSFORM);

  component_t *animation =
      game_object_get_component(game->player, COMPONENT_ANIMATION);

  component_t *cryoanim =
      game_object_get_component(game->cryopod, COMPONENT_ANIMATION);
  if (animation) {
    animation_update(&animation->data.animation.params, delta_time);
    animation_update(&cryoanim->data.animation.params, delta_time);
  }

  // Horizontal movement
  if (game->move_right)
    transform->data.transform.x += PLAYER_SPEED * delta_time;

  if (game->move_left)
    transform->data.transform.x -= PLAYER_SPEED * delta_time;

  // // Vertical movement
  // if (game->move_up)
  //   game->player->y += PLAYER_SPEED * delta_time;
  //
  // if (game->move_down)
  //   game->player->y -= PLAYER_SPEED * delta_time;

  // TODO: physics system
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
