#ifndef WAYTERRA_GAME_MAP_H
#define WAYTERRA_GAME_MAP_H

#define CHUNK_WIDTH 16
#define CHUNK_HEIGHT 16

#define MAP_WIDTH 256
#define MAP_HEIGHT 64

#define MAP_CHUNKS_X (MAP_WIDTH / CHUNK_WIDTH)
#define MAP_CHUNKS_Y (MAP_HEIGHT / CHUNK_HEIGHT)

#define TILE_SIZE 16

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

/* Map initialization and loading */
void init_map(map_t *map);
int load_map(map_t *map, const char *filename);

/* Coordinate conversion */
int world_to_tile(float position);

/* Tile access */
tile_type_t get_tile(map_t *map, int tile_x, int tile_y);
tile_type_t get_tile_at_position(map_t *map, float world_x, float world_y);

/* Tile properties */
int is_tile_solid(tile_type_t tile);

#endif
