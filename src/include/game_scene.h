#ifndef WAYTERRA_GAME_SCENE_H
#define WAYTERRA_GAME_SCENE_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_GAME_OBJECTS 4096

// Map configuration (sizes the tilemap component below)
#define CHUNK_WIDTH 16
#define CHUNK_HEIGHT 16

#define MAP_WIDTH 64
#define MAP_HEIGHT 64

#define TILE_SIZE 16

#define MAP_CHUNKS_X (MAP_WIDTH / CHUNK_WIDTH)
#define MAP_CHUNKS_Y (MAP_HEIGHT / CHUNK_HEIGHT)

typedef enum {
  TILE_AIR = -1,
  TILE_DIRT = 0,
  TILE_GRASS,
  TILE_STONE,
  TILE_SAND,
  TILE_WOOD
} tile_type_t;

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
  COMPONENT_COLLIDER,
  COMPONENT_PHYSICS,
  COMPONENT_TILEMAP,
} component_type_t;

typedef struct game_object_t game_object_t;

typedef struct {
  float x, y;
  float width, height;
  bool enabled;
} collider_component_t;

typedef struct {
  float velocity_x;
  float velocity_y;

  bool enabled;
  bool use_gravity;
  bool grounded;
} physics_component_t;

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
  bool looping;
} animation_params_t;

typedef struct {
  float time;
  float duration;

  void (*callback)(game_object_t *object);
} animation_keyframe_t;

typedef struct {
  animation_keyframe_t *keyframes;
  size_t keyframe_count;
  size_t current_keyframe;

  float timer;

  bool playing;
} animation_t;

typedef struct {
  const char *texturePath;
  unsigned int texture;

  animation_params_t params;
  animation_t timeline;
} animation_component_t;

typedef enum { CHUNK_TYPE_UNIFORM, CHUNK_TYPE_MIXED } chunk_type_t;

typedef struct {
  chunk_type_t type;

  union {
    int uniformTile;
    int *tiles;
  } data;

} chunk_t;

typedef struct {
  chunk_t chunks[MAP_CHUNKS_Y][MAP_CHUNKS_X];
} tile_layer_t;

typedef struct {
  tile_layer_t background;
  tile_layer_t terrain;
} tilemap_t;

typedef struct {
  const char *texturePath;
  unsigned int texture;
  int tilesetSize;
  int tileSize;

  tilemap_t *map;
} tilemap_component_t;

typedef union {
  transform_component_t transform;
  sprite_component_t sprite;
  animation_component_t animation;
  collider_component_t collider;
  physics_component_t physics;
  tilemap_component_t tilemap;
} component_data_t;

typedef struct {
  component_type_t type;
  component_data_t data;
} component_t;

#define MAX_COMPONENTS 8

struct game_object_t {
  render_type_t render_type;

  component_t components[MAX_COMPONENTS];
  size_t component_count;
};

typedef struct {
  game_object_t objects[MAX_GAME_OBJECTS];
  size_t count;
} game_scene_t;

#endif
