#include "renderers/tilemap_renderer.h"
#include "renderer_utils.h"
#include <wlr/util/log.h>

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

#define TILE_SIZE 16.0f

static void draw_tile(wayterra_renderer_t *r, tilemap_shader_t *shader,
                      const tileset_t *tileset, int x, int y, int tileId) {

  if (tileset->texture == 0 || tileId == TILE_AIR) {
    return;
  }

  // Model matrix: position and dimensions of the tile.
  mat4 model;
  glm_mat4_identity(model);

  vec3 position = {x * TILE_SIZE, y * TILE_SIZE, 0.0f};

  vec3 scale = {TILE_SIZE, TILE_SIZE, 1.0f};

  glm_translate(model, position);
  glm_scale(model, scale);

  glUniformMatrix4fv(shader->base.modelLoc, 1, GL_FALSE,
                     (const GLfloat *)model);

  // Select the tile within the tileset.
  glUniform1f(shader->tile_id_loc, (GLfloat)tileId);

  glUniform1f(shader->tileset_size_loc, tileset->tilesetSize);
  // Bind the tileset texture.
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tileset->texture);
  glUniform1i(shader->textureLoc, 0);

  // Draw the unit quad.
  glDrawArrays(GL_TRIANGLES, 0, 6);
}

void tilemap_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                           int width, int height) {
  tilemap_shader_t *shader = &r->tilemapShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r, &shader->base);

  // Projection matrix
  mat4 projection;

  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // Zoom first, then translate. cglm post-multiplies, so the view
  // becomes S * T: the offset is applied in world (pre-zoom) units,
  // which is what the camera_offset formula below assumes. Scaling
  // after the translation (T * S) would divide the offset by `scale`
  // and push the player off center by that factor.
  mat4 view;
  glm_mat4_identity(view);

  float scale = game->cameraZoom;
  vec3 zoom = {scale, scale, 1.0f};
  glm_scale(view, zoom);

  // Center the camera on the player.
  if (game->player != NULL) {
    vec3 camera_offset = {width / (2.0f * scale) - game->player->transform.x -
                              game->player->transform.width / 2.0f,

                          height / (2.0f * scale) - game->player->transform.y -
                              game->player->transform.height / 2.0f,

                          0.0f};

    glm_translate(view, camera_offset);
  }

  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  glEnable(GL_BLEND);

  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // The tiles form the background layer, so they must not write depth
  // (that would occlude everything drawn after them at the same z).
  glDisable(GL_DEPTH_TEST);

  for (int cy = 0; cy < MAP_CHUNKS_Y; cy++) {
    for (int cx = 0; cx < MAP_CHUNKS_X; cx++) {

      chunk_t *chunk = &game->map.chunks[cy][cx];

      for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int x = 0; x < CHUNK_WIDTH; x++) {

          int tileId = chunk->tiles[y][x];

          int worldX = cx * CHUNK_WIDTH + x;
          int worldY = cy * CHUNK_HEIGHT + y;

          draw_tile(r, shader, &game->tilemapSprite, worldX,
                    MAP_HEIGHT - 1 - worldY, tileId);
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
