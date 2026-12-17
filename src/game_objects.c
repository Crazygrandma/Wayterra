#include "game_internal.h"
#include <stdlib.h>

component_t *game_object_add_component(game_object_t *object,
                                       component_type_t type) {

  if (object == NULL || object->component_count >= MAX_COMPONENTS) {
    return NULL;
  }

  component_t *component = &object->components[object->component_count++];

  *component = (component_t){
      .type = type,
  };

  return component;
}

component_t *game_object_get_component(game_object_t *object,
                                       component_type_t type) {

  for (size_t i = 0; i < object->component_count; i++) {
    if (object->components[i].type == type) {
      return &object->components[i];
    }
  }

  return NULL;
}
game_object_t *game_scene_add_object(game_scene_t *scene) {
  if (scene == NULL || scene->count >= MAX_GAME_OBJECTS) {
    return NULL;
  }

  game_object_t *object = &scene->objects[scene->count++];

  return object;
}

// player_t *game_add_player(wayterra_game_t *game, transform_t transform,
//                           sprite_t sprite, animation_t animation) {
//   if (game == NULL) {
//     return NULL;
//   }
//
//   player_t *player = calloc(1, sizeof(player_t));
//
//   if (player == NULL) {
//     return NULL;
//   }
//
//   player->x = transform.x;
//   player->y = transform.y;
//   player->width = transform.width;
//   player->height = transform.height;
//
//   player->sprite = (animated_sprite_t){
//       .transform = transform,
//       .sprite = sprite,
//       .animation = animation,
//   };
//
//   game->player = player;
//
//   return player;
// }
//
// animated_sprite_t *game_add_animated_sprite(wayterra_game_t *game,
//                                             transform_t transform,
//                                             sprite_t sprite,
//                                             animation_t animation) {
//   game_object_t *object =
//       game_scene_add_object(&game->scene, GAME_OBJECT_ANIMATED_SPRITE);
//
//   if (object == NULL) {
//     return NULL;
//   }
//
//   object->data.animated_sprite = (animated_sprite_t){
//       .transform = transform,
//       .sprite = sprite,
//       .animation = animation,
//   };
//
//   return &object->data.animated_sprite;
// }
//
// game_sprite_t *game_add_sprite(wayterra_game_t *game, transform_t transform,
//                                sprite_t sprite) {
//   game_object_t *object =
//       game_scene_add_object(&game->scene, GAME_OBJECT_SPRITE);
//
//   if (object == NULL) {
//     return NULL;
//   }
//
//   object->data.sprite = (game_sprite_t){
//       .transform = transform,
//       .sprite = sprite,
//   };
//
//   return &object->data.sprite;
// }
