#ifndef WAYTERRA_GAME_MAP_H
#define WAYTERRA_GAME_MAP_H

#define CHUNK_WIDTH 16
#define CHUNK_HEIGHT 16

#define MAP_WIDTH 256
#define MAP_HEIGHT 64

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

typedef struct {
  tile_type_t tiles[CHUNK_HEIGHT][CHUNK_WIDTH];
} chunk_t;

typedef struct {
  chunk_t chunks[MAP_CHUNKS_Y][MAP_CHUNKS_X];
} map_t;

void init_map(map_t *map);
int load_map(map_t *map, const char *filename);

#endif
