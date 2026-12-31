#ifndef WAYTERRA_GAME_MAP_H
#define WAYTERRA_GAME_MAP_H
#include "game_scene.h"

int init_tile_layer(tile_layer_t *layer, const char *filename);
//
// /* Coordinate conversion */
// int world_to_tile(float position);
//
// /* Tile access */
// tile_type_t get_tile(map_t *map, int tile_x, int tile_y);
// tile_type_t get_tile_at_position(map_t *map, float world_x, float world_y);
//
// /* Tile properties */
bool tilemap_is_solid(tilemap_t *map, int tileX, int tileY);

#endif
