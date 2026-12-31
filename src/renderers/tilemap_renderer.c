#include "renderers/tilemap_renderer.h"
#include "game_internal.h"
#include "game_scene.h"
#include "renderer_utils.h"
#include <wlr/util/log.h>

#define RENDER_DISTANCE 3

void init_tilemap_shader(tilemap_shader_t *shader) {

  shader->base.program = create_shader_program_from_files(
      "src/shaders/vertex.glsl", "src/shaders/tilemap.glsl");

  if (!shader->base.program) {
    wlr_log(WLR_ERROR, "Failed to create shader program");
    return;
  }

  wlr_log(WLR_DEBUG, "Shader program: %u", shader->base.program);

  shader->base.posLoc = glGetAttribLocation(shader->base.program, "aPos");
  shader->base.uvLoc = glGetAttribLocation(shader->base.program, "aUV");

  shader->textureLoc =
      glGetUniformLocation(shader->base.program, "tilesetTexture");

  shader->base.projectionLoc =
      glGetUniformLocation(shader->base.program, "uProjection");
  shader->base.viewLoc = glGetUniformLocation(shader->base.program, "uView");
  shader->base.modelLoc = glGetUniformLocation(shader->base.program, "uModel");

  shader->tile_id_loc = glGetUniformLocation(shader->base.program, "tileId");
  shader->tileset_size_loc =
      glGetUniformLocation(shader->base.program, "tilesetSize");
}

static void draw_tile(wayterra_renderer_t *r, tilemap_shader_t *shader,
                      const tilemap_component_t *tilemap, int tileId, int x,
                      int y) {

  if (tilemap->texture == 0 || tileId == TILE_AIR) {
    return;
  }

  mat4 model;
  glm_mat4_identity(model);

  vec3 position = {x * tilemap->tileSize, y * tilemap->tileSize, 0.0f};

  vec3 scale = {tilemap->tileSize, tilemap->tileSize, 1.0f};

  glm_translate(model, position);
  glm_scale(model, scale);

  glUniformMatrix4fv(shader->base.modelLoc, 1, GL_FALSE,
                     (const GLfloat *)model);

  glUniform1f(shader->tile_id_loc, (GLfloat)tileId);
  glUniform1f(shader->tileset_size_loc, tilemap->tilesetSize);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tilemap->texture);
  glUniform1i(shader->textureLoc, 0);

  glDrawArrays(GL_TRIANGLES, 0, 6);
}

static void draw_tile_layer(wayterra_renderer_t *r, tilemap_shader_t *shader,
                            tilemap_component_t *tilemap, tile_layer_t *layer,
                            int startX, int endX, int startY, int endY) {
  for (int chunkY = startY; chunkY <= endY; chunkY++) {
    for (int chunkX = startX; chunkX <= endX; chunkX++) {
      chunk_t *chunk = &layer->chunks[chunkY][chunkX];

      if (chunk->type == CHUNK_TYPE_UNIFORM &&
          chunk->data.uniformTile == TILE_AIR) {
        continue;
      }

      for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int x = 0; x < CHUNK_WIDTH; x++) {
          int tileId = chunk->type == CHUNK_TYPE_UNIFORM
                           ? chunk->data.uniformTile
                           : chunk->data.tiles[y * CHUNK_WIDTH + x];

          if (tileId == TILE_AIR) {
            continue;
          }

          int worldX = chunkX * CHUNK_WIDTH + x;
          int worldY = chunkY * CHUNK_HEIGHT + y;

          draw_tile(r, shader, tilemap, tileId, worldX,
                    MAP_HEIGHT - 1 - worldY);
        }
      }
    }
  }
}

void tilemap_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                           game_object_t *object, int width, int height) {
  // =========================================================================
  // SETUP: fetch components and make sure there is something to draw
  // =========================================================================
  component_t *component = game_object_get_component(object, COMPONENT_TILEMAP);

  if (!component) {
    return;
  }

  tilemap_component_t *tilemap = &component->data.tilemap;

  if (!tilemap->map || !game->player) {
    return;
  }

  component_t *transform =
      game_object_get_component(game->player, COMPONENT_TRANSFORM);

  if (!transform) {
    return;
  }

  transform_component_t *player = &transform->data.transform;
  tilemap_t *map = tilemap->map;

  // =========================================================================
  // SETUP: find the chunk the player is in
  // =========================================================================
  // Player position in draw-space tiles.
  int playerTileX = (int)floorf(player->x / tilemap->tileSize);
  int playerTileY = (int)floorf(player->y / tilemap->tileSize);

  // Undo the Y flip to get the CSV row.
  int playerRow = MAP_HEIGHT - 1 - playerTileY;

  // Skip drawing if the player is outside the map.
  if (playerTileX < 0 || playerTileX >= MAP_WIDTH || playerRow < 0 ||
      playerRow >= MAP_HEIGHT) {
    return;
  }

  int cx = playerTileX / CHUNK_WIDTH;
  int cy = playerRow / CHUNK_HEIGHT;

  // =========================================================================
  // SETUP: OpenGL state (shader, vertex data, matrices, blending)
  // =========================================================================
  tilemap_shader_t *shader = &r->tilemapShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  // Projection: screen pixels, origin at the top left.
  mat4 projection;
  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);
  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // View: camera transform.
  mat4 view;
  camera_get_view_matrix(&game->camera, view, width, height);
  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  // Alpha blending on, depth test off for 2D drawing.
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_DEPTH_TEST);

  // =========================================================================
  // RENDERING: draw all chunks within RENDER_DISTANCE of the player
  // =========================================================================
  int startX = cx - RENDER_DISTANCE;
  int endX = cx + RENDER_DISTANCE;
  int startY = cy - RENDER_DISTANCE;
  int endY = cy + RENDER_DISTANCE;

  // Clamp to map boundaries.
  if (startX < 0)
    startX = 0;
  if (startY < 0)
    startY = 0;
  if (endX >= MAP_CHUNKS_X)
    endX = MAP_CHUNKS_X - 1;
  if (endY >= MAP_CHUNKS_Y)
    endY = MAP_CHUNKS_Y - 1;

  // Draw background
  draw_tile_layer(r, shader, tilemap, &map->background, startX, endX, startY,
                  endY);

  // Draw terrain
  draw_tile_layer(r, shader, tilemap, &map->terrain, startX, endX, startY,
                  endY);

  // =========================================================================
  // CLEANUP: restore OpenGL state for the next renderer
  // =========================================================================
  glEnable(GL_DEPTH_TEST);

  glDisableVertexAttribArray(shader->base.posLoc);
  glDisableVertexAttribArray(shader->base.uvLoc);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
