#ifndef WAYTERRA_GAME_SCENE_H
#define WAYTERRA_GAME_SCENE_H

#include "game_objects.h"
#include <stddef.h>

#define MAX_GAME_OBJECTS 4096

typedef enum {
  COMPONENT_TRANSFORM,
  COMPONENT_COLLIDER,
  COMPONENT_MATERIAL,
  COMPONENT_SPRITE,
  COMPONENT_ANIMATION,
} component_type_t;

typedef struct {
  float x, y;
  float width, height;
} transform_component_t;

typedef struct {
  // Collision information
} collider_component_t;

typedef enum {
  MATERIAL_SPRITE,
  MATERIAL_ANIMATED_SPRITE,
  MATERIAL_TILEMAP,
} material_type_t;

typedef struct {
  material_type_t type;
} material_component_t;

typedef struct {
  sprite_t sprite;
} sprite_component_t;

typedef struct {
  animation_t animation;
} animation_component_t;

typedef union {
  transform_component_t transform;
  collider_component_t collider;
  material_component_t material;
  sprite_component_t sprite;
  animation_component_t animation;
} component_data_t;

typedef struct {
  component_type_t type;
  component_data_t data;
} component_t;

#define MAX_COMPONENTS 8

typedef struct {
  component_t components[MAX_COMPONENTS];
  size_t component_count;
} game_object_t;

typedef struct {
  game_object_t objects[MAX_GAME_OBJECTS];
  size_t count;
} game_scene_t;

#endif
