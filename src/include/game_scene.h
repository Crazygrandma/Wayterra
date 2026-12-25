#ifndef WAYTERRA_GAME_SCENE_H
#define WAYTERRA_GAME_SCENE_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_GAME_OBJECTS 4096

typedef enum {
  RENDER_TYPE_NONE,
  RENDER_TYPE_SPRITE,
  RENDER_TYPE_ANIMATED_SPRITE,
  RENDER_TYPE_TILEMAP,
} render_type_t;

typedef enum {
  COMPONENT_TRANSFORM,
  COMPONENT_SPRITE,
  COMPONENT_ANIMATION,
  COMPONENT_TILEMAP,
} component_type_t;

typedef struct {
  float x, y;
  float width, height;
} transform_component_t;

typedef struct {
  const char *texturePath;
  unsigned int texture;
} sprite_component_t;

typedef struct {
  int row;
  int rowCount;

  int frameCount;
  int framesPerRow;

  int currentFrame;

  float frameTimer;
  float frameDuration;

  bool inverted;
  bool enabled;
} animation_params_t;

typedef struct {
  const char *texturePath;
  unsigned int texture;

  animation_params_t params;
} animation_component_t;

typedef union {
  transform_component_t transform;
  sprite_component_t sprite;
  animation_component_t animation;
} component_data_t;

typedef struct {
  component_type_t type;
  component_data_t data;
} component_t;

#define MAX_COMPONENTS 8

typedef struct {
  render_type_t render_type;

  component_t components[MAX_COMPONENTS];
  size_t component_count;
} game_object_t;

typedef struct {
  game_object_t objects[MAX_GAME_OBJECTS];
  size_t count;
} game_scene_t;

#endif
