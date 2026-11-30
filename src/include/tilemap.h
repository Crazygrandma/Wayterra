#ifndef WAYTERRA_TILEMAP_H
#define WAYTERRA_TILEMAP_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int width;
    int height;
    int tile_width;
    int tile_height;
    int *tiles;
} tilemap_t;


#endif
