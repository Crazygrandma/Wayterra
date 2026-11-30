#include "game_map.h"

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
