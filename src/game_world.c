#include "game_anim.h"
#include "game_internal.h"
#include "game_scene.h"

#include <stdbool.h>

#define MAP_PATH "assets/shipmap.csv"

// Temporary player position and size.
#define PLAYER_X 0.0f
#define PLAYER_Y 0.0f
#define PLAYER_WIDTH 64.0f
#define PLAYER_HEIGHT 64.0f

#define PLAYER_SECONDS_PER_FRAME 0.15f

#define SCREEN_WIDTH 1920.0f
#define SCREEN_HEIGHT 1080.0f

static game_object_t *game_world_add_sprite(wayterra_game_t *game,
                                            const char *texturePath, float x,
                                            float y, float width,
                                            float height) {

  game_object_t *object = game_scene_add_object(&game->scene);

  object->render_type = RENDER_TYPE_SPRITE;

  component_t *transform =
      game_object_add_component(object, COMPONENT_TRANSFORM);

  component_t *sprite = game_object_add_component(object, COMPONENT_SPRITE);

  transform->data.transform = (transform_component_t){
      .x = x,
      .y = y,
      .width = width,
      .height = height,
  };

  sprite->data.sprite = (sprite_component_t){
      .texturePath = texturePath,
      .texture = 0,
  };

  return object;
}

void game_world_init(wayterra_game_t *game) {

  // Player
  game_object_t *player = game_scene_add_object(&game->scene);
  game->player = player;
  // Init default camera
  game->camera = (camera_t){
      .x = 0.0f,
      .y = 0.0f,
      .zoom = 1.0f,
      .target = player,
  };

  player->render_type = RENDER_TYPE_ANIMATED_SPRITE;

  component_t *transform =
      game_object_add_component(player, COMPONENT_TRANSFORM);

  component_t *animation =
      game_object_add_component(player, COMPONENT_ANIMATION);

  transform->data.transform = (transform_component_t){
      .x = 0,
      .y = 0,
      .width = 100,
      .height = 100,
  };

  animation->data.animation = (animation_component_t){
      .texturePath = "elisePlayerAnim.png",
      .texture = 0,

      .params =
          {
              .rowCount = 3,
              .framesPerRow = 8,

              .row = PLAYER_IDLE.row,
              .frameCount = PLAYER_IDLE.frameCount,
              .frameDuration = PLAYER_IDLE.frameDuration,

              .currentFrame = 0,
              .frameTimer = 0.0f,

              .inverted = false,
              .enabled = true,
          },
  };

  // World sprites
  game_world_add_sprite(game, "tilesetTexture.png", -64, 0, 32, 32);
  // game_world_add_sprite(game, "tilemapsand.png", 64, 0, 32, 32);
  //
  // game_world_add_sprite(game, "tilemapsand.png", 0, -64, 32, 32);
  // game_world_add_sprite(game, "tilemapsand.png", 0, 64, 32, 32);
  //
  // game_world_add_sprite(game, "tilemapsand.png", -64, -64, 32, 32);
  // game_world_add_sprite(game, "tilemapsand.png", 64, -64, 32, 32);
  //
  // game_world_add_sprite(game, "tilemapsand.png", -64, 64, 32, 32);
  // game_world_add_sprite(game, "tilemapsand.png", 64, 64, 32, 32);
}
