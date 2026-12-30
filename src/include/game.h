#ifndef WAYTERRA_GAME_H
#define WAYTERRA_GAME_H

#include <stdbool.h>

#include "game_scene.h"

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
  game_object_t *tilemap;

  tilemap_t mapdata;

  bool cryopod_animation_started;
  // World data
  // Camera
  camera_t camera;

  // Used by compositor
  float movement_dx;
  float movement_dy;

  bool grounded;

  double timer;
  double last_time;

  bool movement_mode;
  bool zoom_modifier;

  bool move_right;
  bool move_left;
  bool move_up;
  bool move_down;

} wayterra_game_t;

void game_init(wayterra_game_t *game);
void game_update(wayterra_game_t *game, float delta_time);

// // /* Map initialization and loading */
// void init_map(tilemap_t *map);
// int load_map(tilemap_t *map, const char *filename);
#endif
