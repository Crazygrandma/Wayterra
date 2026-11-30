#include "game_world.h"
#include "game_internal.h"

#include <stdbool.h>
#include <stdio.h>

#define MAP_PATH "assets/map.csv"

// Temporary player position and size.
#define PLAYER_X 1350.0f
#define PLAYER_Y 400.0f
#define PLAYER_WIDTH 64.0f
#define PLAYER_HEIGHT 64.0f

#define PLAYER_SECONDS_PER_FRAME 0.1f

#define SCREEN_WIDTH 1920.0f
#define SCREEN_HEIGHT 1080.0f

void game_world_init(wayterra_game_t *game) {

  // Initialize map with air tiles.
  init_map(&game->map);

  // Load map data from CSV.
  if (!load_map(&game->map, MAP_PATH)) {
    fprintf(stderr, "Failed to load world map!\n");
    return;
  }

  // Initialize tilemap tileset.
  game->tilemapSprite = (sprite_t){
      .texturePath = "assets/tilesetTexture.png",
      .texture = 0,
      .inverted = false,
  };

  // Initialize player.
  game->player =
      game_add_animated_sprite(game,
                               (transform_t){
                                   .x = PLAYER_X,
                                   .y = PLAYER_Y,
                                   .z = 0.0f,
                                   .width = PLAYER_WIDTH,
                                   .height = PLAYER_HEIGHT,
                               },
                               (sprite_t){
                                   .texturePath = "assets/playerAnim.png",
                                   .texture = 0,
                                   .inverted = false,
                               },
                               (animation_t){
                                   .row = 0,
                                   .rowCount = 2,
                                   .frameCount = 11,
                                   .cellWidth = 64.0f,
                                   .cellHeight = 64.0f,
                                   .sheetWidth = 768.0f,
                                   .sheetHeight = 128.0f,
                                   .currentFrame = 0,
                                   .timeToNextFrame = PLAYER_SECONDS_PER_FRAME,
                                   .enabled = false,
                               });
}
