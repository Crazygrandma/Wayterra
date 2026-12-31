#include "game_anim.h"
#include "game_internal.h"
#include "game_map.h"
#include "game_scene.h"

#include <stdbool.h>
#include <stdio.h>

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

static animation_keyframe_t cryopod_keyframes[] = {
    {
        .time = 5.0f,
        .duration = 0.0f,
        .callback = start_sprite_animation,
    },
    {
        .time = 10.0f,
        .duration = 0.0f,
        .callback = stop_sprite_animation,
    },
};

static int init_map(tilemap_t *map, const char *backgroundFile,
                    const char *terrainFile) {
  if (!init_tile_layer(&map->background, backgroundFile))
    return 0;

  if (!init_tile_layer(&map->terrain, terrainFile))
    return 0;

  return 1;
}

void game_world_init(wayterra_game_t *game) {

  // TILEMAP

  if (!init_map(&game->mapdata, "ship_Background.csv", "ship_Terrain.csv")) {
    fprintf(stderr, "Could not initialize tilemap\n");
    return;
  }

  game_object_t *tilemap = game_scene_add_object(&game->scene);
  game->tilemap = tilemap;
  tilemap->render_type = RENDER_TYPE_TILEMAP;

  component_t *tilemaptransform =
      game_object_add_component(tilemap, COMPONENT_TRANSFORM);

  component_t *tilemapcomponent =
      game_object_add_component(tilemap, COMPONENT_TILEMAP);

  tilemaptransform->data.transform = (transform_component_t){
      .x = 0,
      .y = 0,
      .width = 100,
      .height = 100,
  };

  tilemapcomponent->data.tilemap =
      (tilemap_component_t){.texturePath = "shipTilesetTexture.png",
                            .texture = 0,
                            .tilesetSize = 3,
                            .tileSize = 16,
                            .map = &game->mapdata};

  game_object_t *cryopod = game_scene_add_object(&game->scene);
  game->cryopod = cryopod;
  cryopod->render_type = RENDER_TYPE_ANIMATED_SPRITE;
  component_t *t = game_object_add_component(cryopod, COMPONENT_TRANSFORM);
  component_t *a = game_object_add_component(cryopod, COMPONENT_ANIMATION);

  t->data.transform = (transform_component_t){
      .x = 1720,
      .y = 650,
      .width = 192,
      .height = 128,
  };

  a->data.animation = (animation_component_t){
      .texturePath = "cryoanim.png",
      .texture = 0,

      .params =
          {
              .rowCount = 1,
              .framesPerRow = 22,

              .row = 0,
              .frameCount = 22,
              .frameDuration = 0.4f,

              .currentFrame = 0,
              .frameTimer = 0.0f,

              .inverted = false,
              .enabled = false,
              .looping = false,
          },
      .timeline =
          {
              .keyframes = cryopod_keyframes,
              .keyframe_count =
                  sizeof(cryopod_keyframes) / sizeof(cryopod_keyframes[0]),
              .current_keyframe = 0,
              .timer = 0.0f,
              .playing = true,
          },
  };

  // // World sprites
  // game_world_add_sprite(game, "cryoclose.png", 0, 0, 96, 64);
  // game_world_add_sprite(game, "cryoopen.png", 100, 0, 96, 64);
  // Player
  game_object_t *player = game_scene_add_object(&game->scene);
  game->player = player;
  // Init default camera
  game->camera = (camera_t){
      .x = 0.0f,
      .y = 0.0f,
      .zoom = 2.0f,
      .target = player,
  };

  player->render_type = RENDER_TYPE_ANIMATED_SPRITE;

  component_t *transform =
      game_object_add_component(player, COMPONENT_TRANSFORM);

  component_t *animation =
      game_object_add_component(player, COMPONENT_ANIMATION);

  component_t *collider = game_object_add_component(player, COMPONENT_COLLIDER);

  component_t *physics = game_object_add_component(player, COMPONENT_PHYSICS);

  transform->data.transform = (transform_component_t){
      .x = 0,
      .y = 500,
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
              .looping = true,
          },
  };

  collider->data.collider = (collider_component_t){
      .x = 40,
      .y = 25,
      .width = 30,
      .height = 50,
      .enabled = true,
  };

  physics->data.physics = (physics_component_t){
      .use_gravity = true,
      .grounded = false,
      .enabled = true,
  };
}
