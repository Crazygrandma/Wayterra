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
