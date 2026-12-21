#ifndef WAYTERRA_GAME_TYPES_H
#define WAYTERRA_GAME_TYPES_H

#include <stdbool.h>

typedef struct {
  const char *texturePath;
  unsigned int texture;

  int tilesetSize; // Number of tiles per row/column
  int tileWidth;   // Pixel width of an individual tile
  int tileHeight;  // Pixel height of an individual tile

} tileset_t;

typedef struct {
  int row;
  int rowCount;
  int frameCount;

  float cellWidth;
  float cellHeight;

  float sheetWidth;
  float sheetHeight;

  int currentFrame;
  float timeToNextFrame;

  bool enabled;
} animation_t;

#endif
