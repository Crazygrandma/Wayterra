#ifndef WAYTERRA_GAME_H
#define WAYTERRA_GAME_H

#include "game_map.h"
#include "game_scene.h"
#include "game_types.h"
#include <stdbool.h>

typedef struct {
  float x;
  float y;
  float zoom;

  game_object_t *target;
} camera_t;

typedef struct {
  game_scene_t scene;

  // Current objects
  game_object_t *player;
  game_object_t *cryopod;

  bool cryopod_animation_started;
  // World data
  map_t map;

  // Tilemap tileset
  tileset_t tilemapSprite;

  // Camera
  camera_t camera;

  // Used by compositor
  float movement_dx;
  float movement_dy;

  bool grounded;

  double timer;
  double last_time;

  bool movement_mode;

  bool move_right;
  bool move_left;
  bool move_up;
  bool move_down;

} wayterra_game_t;

void game_init(wayterra_game_t *game);
void game_update(wayterra_game_t *game, float delta_time);

#endif
