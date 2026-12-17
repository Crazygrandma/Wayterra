#include "game_map.h"
#include <math.h>
#include <stdio.h>

// Initialize all chunks with air tiles.
void init_map(map_t *map) {
  for (int cy = 0; cy < MAP_CHUNKS_Y; cy++) {
    for (int cx = 0; cx < MAP_CHUNKS_X; cx++) {
      for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int x = 0; x < CHUNK_WIDTH; x++) {
          map->chunks[cy][cx].tiles[y][x] = TILE_AIR;
        }
      }
    }
  }
}

// Load map data from CSV.
int load_map(map_t *map, const char *filename) {
  FILE *file = fopen(filename, "r");

  if (!file) {
    perror("Failed to open map");
    return 0;
  }

  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      int value;

      if (fscanf(file, "%d,", &value) != 1) {
        fprintf(stderr, "Error reading map at (%d, %d)\n", x, y);

        fclose(file);
        return 0;
      }

      // Convert world coordinates to chunk coordinates.
      int cx = x / CHUNK_WIDTH;
      int cy = y / CHUNK_HEIGHT;

      // Convert world coordinates to local chunk coordinates.
      int lx = x % CHUNK_WIDTH;
      int ly = y % CHUNK_HEIGHT;

      map->chunks[cy][cx].tiles[ly][lx] = (tile_type_t)value;
    }
  }

  fclose(file);
  return 1;
}

int world_to_tile(float position) { return (int)floorf(position / TILE_SIZE); }

tile_type_t get_tile(map_t *map, int tile_x, int tile_y) {
  if (map == NULL) {
    return TILE_AIR;
  }

  // Map boundaries
  if (tile_x < 0 || tile_x >= MAP_WIDTH || tile_y < 0 || tile_y >= MAP_HEIGHT) {
    return TILE_AIR;
  }

  int chunk_x = tile_x / CHUNK_WIDTH;
  int chunk_y = tile_y / CHUNK_HEIGHT;

  int local_x = tile_x % CHUNK_WIDTH;
  int local_y = tile_y % CHUNK_HEIGHT;

  return map->chunks[chunk_y][chunk_x].tiles[local_y][local_x];
}

tile_type_t get_tile_at_position(map_t *map, float world_x, float world_y) {
  int tile_x = world_to_tile(world_x);
  int tile_y = world_to_tile(world_y);

  return get_tile(map, tile_x, tile_y);
}

int is_tile_solid(tile_type_t tile) { return tile != TILE_AIR; }
