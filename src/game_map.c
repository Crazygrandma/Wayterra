#include "game_map.h"
#include "game_scene.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
static int chunk_convert_to_mixed(chunk_t *chunk) {
  tile_type_t *tiles = malloc(CHUNK_WIDTH * CHUNK_HEIGHT * sizeof(tile_type_t));

  if (!tiles) {
    return 0;
  }

  for (int i = 0; i < CHUNK_WIDTH * CHUNK_HEIGHT; i++) {
    tiles[i] = chunk->data.uniformTile;
  }

  chunk->data.tiles = tiles;
  chunk->type = CHUNK_TYPE_MIXED;

  return 1;
}

static int build_asset_path(char *out, size_t size, const char *relative_path) {
  int len =
      snprintf(out, size, WAYTERRA_DATA_DIR "/src/assets/%s", relative_path);

  if (len < 0 || (size_t)len >= size) {
    fprintf(stderr, "Asset path too long: %s\n", relative_path);
    return 0;
  }

  return 1;
}

int init_map(tilemap_t *map, const char *filename) {
  char full_path[PATH_MAX];

  if (!build_asset_path(full_path, sizeof(full_path), filename)) {
    return 0;
  }

  FILE *file = fopen(full_path, "r");

  if (!file) {
    perror(full_path);
    return 0;
  }

  // Initialize chunks.
  for (int cy = 0; cy < MAP_CHUNKS_Y; cy++) {
    for (int cx = 0; cx < MAP_CHUNKS_X; cx++) {
      map->chunks[cy][cx].type = CHUNK_TYPE_UNIFORM;
      map->chunks[cy][cx].data.uniformTile = TILE_AIR;
    }
  }

  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      int value;

      if (fscanf(file, "%d,", &value) != 1) {
        fprintf(stderr, "Error reading map at (%d, %d)\n", x, y);
        fclose(file);
        return 0;
      }

      int cx = x / CHUNK_WIDTH;
      int cy = y / CHUNK_HEIGHT;

      int lx = x % CHUNK_WIDTH;
      int ly = y % CHUNK_HEIGHT;

      chunk_t *chunk = &map->chunks[cy][cx];

      if (chunk->type == CHUNK_TYPE_UNIFORM) {
        // First tile initializes the chunk.
        if (lx == 0 && ly == 0) {
          chunk->data.uniformTile = (tile_type_t)value;
        }
        // Different tile: convert to mixed.
        else if (chunk->data.uniformTile != value) {
          if (!chunk_convert_to_mixed(chunk)) {
            fclose(file);
            return 0;
          }

          chunk->data.tiles[ly * CHUNK_WIDTH + lx] = (tile_type_t)value;
        }
      } else {
        chunk->data.tiles[ly * CHUNK_WIDTH + lx] = (tile_type_t)value;
      }
    }
  }

  fclose(file);

  // Debug: print the first chunk
  const chunk_t *first = &map->chunks[0][0];
  int is_uniform = first->type == CHUNK_TYPE_UNIFORM;

  printf("Chunk (0, 0): %s\n", is_uniform ? "UNIFORM" : "MIXED");

  for (int ly = 0; ly < CHUNK_HEIGHT; ly++) {
    for (int lx = 0; lx < CHUNK_WIDTH; lx++) {
      tile_type_t tile = is_uniform ? first->data.uniformTile
                                    : first->data.tiles[ly * CHUNK_WIDTH + lx];
      printf("%3d ", (int)tile);
    }
    printf("\n");
  }

  return 1;
}

// int world_to_tile(float position) { return (int)floorf(position / TILE_SIZE);
// }

// tile_type_t get_tile(tilemap_t *map, int tile_x, int tile_y) {
//   if (map == NULL) {
//     return TILE_AIR;
//   }
//
//   // Map boundaries
//   if (tile_x < 0 || tile_x >= MAP_WIDTH || tile_y < 0 || tile_y >=
//   MAP_HEIGHT) {
//     return TILE_AIR;
//   }
//
//   int chunk_x = tile_x / CHUNK_WIDTH;
//   int chunk_y = tile_y / CHUNK_HEIGHT;
//
//   int local_x = tile_x % CHUNK_WIDTH;
//   int local_y = tile_y % CHUNK_HEIGHT;
//
//   return map->chunks[chunk_y][chunk_x].tiles[local_y][local_x];
// }
//
// tile_type_t get_tile_at_position(tilemap_t *map, float world_x, float
// world_y) {
//   int tile_x = world_to_tile(world_x);
//   int tile_y = world_to_tile(world_y);
//
//   return get_tile(map, tile_x, tile_y);
// }
//
// int is_tile_solid(tile_type_t tile) { return tile != TILE_AIR; }
