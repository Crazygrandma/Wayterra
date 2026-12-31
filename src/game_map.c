#include "game_map.h"
#include "game_scene.h"
#include <limits.h>
#include <stdbool.h>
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

int init_tile_layer(tile_layer_t *layer, const char *filename) {
  char full_path[PATH_MAX];

  if (!build_asset_path(full_path, sizeof(full_path), filename)) {
    return 0;
  }

  FILE *file = fopen(full_path, "r");

  if (!file) {
    perror(full_path);
    return 0;
  }

  // Initialize layer.
  for (int cy = 0; cy < MAP_CHUNKS_Y; cy++) {
    for (int cx = 0; cx < MAP_CHUNKS_X; cx++) {
      layer->chunks[cy][cx].type = CHUNK_TYPE_UNIFORM;
      layer->chunks[cy][cx].data.uniformTile = TILE_AIR;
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

      chunk_t *chunk = &layer->chunks[cy][cx];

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
  return 1;
}

bool tilemap_is_solid(tilemap_t *map, int tileX, int tileY) {
  if (!map) {
    return false;
  }

  // Check map boundaries.
  if (tileX < 0 || tileX >= MAP_WIDTH || tileY < 0 || tileY >= MAP_HEIGHT) {
    return false;
  }

  // Calculate chunk coordinates.
  int chunkX = tileX / CHUNK_WIDTH;
  int chunkY = tileY / CHUNK_HEIGHT;

  // Calculate local tile coordinates.
  int localX = tileX % CHUNK_WIDTH;
  int localY = tileY % CHUNK_HEIGHT;

  chunk_t *chunk = &map->terrain.chunks[chunkY][chunkX];

  // Uniform chunk.
  if (chunk->type == CHUNK_TYPE_UNIFORM) {
    return chunk->data.uniformTile != TILE_AIR;
  }

  // Individual tiles.
  int tileId = chunk->data.tiles[localY * CHUNK_WIDTH + localX];

  return tileId != TILE_AIR;
}
