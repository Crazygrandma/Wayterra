#ifndef WAYTERRA_GAME_H
#define WAYTERRA_GAME_H

#include "game_map.h"
#include "game_scene.h"
#include "game_types.h"
#include <stdbool.h>

typedef struct {
  // Physics
  float x;
  float y;
  float width;
  float height;

  float velocity_x;
  float velocity_y;

  bool grounded;

  // Visual representation
  animated_sprite_t sprite;

} player_t;

typedef struct {
  game_scene_t scene;

  sprite_t background;
  // World data
  map_t map;

  // Tilemap tileset
  tileset_t tilemapSprite;
  // Player
  player_t *player;

  float velocity_x;
  float velocity_y;

  bool grounded;
  float cameraZoom;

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
