#include "renderers/tilemap_renderer.h"
#include "game_internal.h"
#include "game_scene.h"
#include "renderer_utils.h"
#include <wlr/util/log.h>
#define RENDER_DISTANCE 2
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

void tilemap_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                           game_object_t *object, int width, int height) {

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

  // Determine player chunk.
  int playerTileX = (int)(player->x / tilemap->tileSize);
  int playerTileY = (int)(player->y / tilemap->tileSize);

  int playerChunkX = playerTileX / CHUNK_WIDTH;
  int playerChunkY = playerTileY / CHUNK_HEIGHT;

  tilemap_t *map = tilemap->map;

  int startX = 0;
  int endX = MAP_CHUNKS_X - 1;

  int startY = 0;
  int endY = MAP_CHUNKS_Y - 1;

  // Clamp to map boundaries.
  if (startX < 0)
    startX = 0;
  if (startY < 0)
    startY = 0;

  if (endX >= MAP_CHUNKS_X)
    endX = MAP_CHUNKS_X - 1;
  if (endY >= MAP_CHUNKS_Y)
    endY = MAP_CHUNKS_Y - 1;

  tilemap_shader_t *shader = &r->tilemapShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  // Projection.
  mat4 projection;

  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // View.
  mat4 view;
  camera_get_view_matrix(&game->camera, view, width, height);

  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glDisable(GL_DEPTH_TEST);

  for (int cy = startY; cy <= endY; cy++) {
    for (int cx = startX; cx <= endX; cx++) {

      chunk_t *chunk = &map->chunks[cy][cx];

      switch (chunk->type) {

      case CHUNK_TYPE_UNIFORM: {
        int tileId = chunk->data.uniformTile;

        if (tileId == TILE_AIR) {
          continue;
        }

        for (int y = 0; y < CHUNK_HEIGHT; y++) {
          for (int x = 0; x < CHUNK_WIDTH; x++) {

            int worldX = cx * CHUNK_WIDTH + x;
            int worldY = cy * CHUNK_HEIGHT + y;

            draw_tile(r, shader, tilemap, worldX, MAP_HEIGHT - 1 - worldY,
                      tileId);
          }
        }

        break;
      }

      case CHUNK_TYPE_MIXED: {
        for (int y = 0; y < CHUNK_HEIGHT; y++) {
          for (int x = 0; x < CHUNK_WIDTH; x++) {

            int tileId = chunk->data.tiles[y * CHUNK_WIDTH + x];

            if (tileId == TILE_AIR) {
              continue;
            }

            int worldX = cx * CHUNK_WIDTH + x;
            int worldY = cy * CHUNK_HEIGHT + y;

            draw_tile(r, shader, tilemap, worldX, MAP_HEIGHT - 1 - worldY,
                      tileId);
          }
        }

        break;
      }
      }
    }
  }

  glEnable(GL_DEPTH_TEST);

  glDisableVertexAttribArray(shader->base.posLoc);
  glDisableVertexAttribArray(shader->base.uvLoc);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
