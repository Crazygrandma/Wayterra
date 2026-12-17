#include "game_world.h"
#include "game_internal.h"
#include "game_types.h"

#include <stdbool.h>
#include <stdio.h>

#define MAP_PATH "assets/shipmap.csv"

// Temporary player position and size.
#define PLAYER_X 0.0f
#define PLAYER_Y 0.0f
#define PLAYER_WIDTH 64.0f
#define PLAYER_HEIGHT 64.0f

#define PLAYER_SECONDS_PER_FRAME 0.15f

#define SCREEN_WIDTH 1920.0f
#define SCREEN_HEIGHT 1080.0f

void game_world_init(wayterra_game_t *game) {

  game_object_t *object = game_scene_add_object(&game->scene);

  component_t *transform =
      game_object_add_component(object, COMPONENT_TRANSFORM);

  transform->data.transform = (transform_component_t){
      .x = 100,
      .y = 100,
      .width = 32,
      .height = 32,
  };
  // // Initialize map with air tiles.
  // init_map(&game->map);
  //
  // // Load map data from CSV.
  // if (!load_map(&game->map, MAP_PATH)) {
  //   fprintf(stderr, "Failed to load world map!\n");
  //   return;
  // }
  //
  // // Initialize tilemap tileset.
  // game->tilemapSprite = (tileset_t){
  //     .texturePath = "shipTilesetTexture.png",
  //     .texture = 0,
  //     .tilesetSize = 3,
  //     .tileWidth = 16,
  //     .tileHeight = 16,
  // };

  game->background = (sprite_t){
      .texturePath = "staticBackground.png",
      .texture = 0,
      .inverted = false,
  };
  //
  // // // Initialize player
  // transform_t player_transform = {
  //     .x = 100.0f,
  //     .y = 100.0f,
  //     .width = 40.0f,
  //     .height = 40.0f,
  // };
  //
  // sprite_t player_sprite = {
  //     .texturePath = "elisePlayerAnim.png",
  //     .texture = 0,
  //     .inverted = false,
  // };
  //
  // animation_t player_animation = {
  //     .row = 0,
  //     .rowCount = 3,
  //     .frameCount = 3,
  //     .cellWidth = 32.0f,
  //     .cellHeight = 32.0f,
  //     .sheetWidth = 256.0f,
  //     .sheetHeight = 96.0f,
  //     .currentFrame = 0,
  //     .timeToNextFrame = PLAYER_SECONDS_PER_FRAME,
  //     .enabled = false,
  // };
  //
  // if (game_add_player(game, player_transform, player_sprite,
  //                     player_animation) == NULL) {
  //   fprintf(stderr, "Failed to initialize player!\n");
  //   return;
  // }
}
