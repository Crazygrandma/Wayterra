#include "renderers/background_renderer.h"
#include "renderer.h"
#include "renderer_utils.h"

#include <wlr/util/log.h>

void init_background_shader(background_shader_t *shader) {
  shader->base.program = create_shader_program_from_files(
      "src/shaders/background.vert", "src/shaders/background.frag");

  if (!shader->base.program) {
    wlr_log(WLR_ERROR, "Failed to create shader program");
    return;
  }

  wlr_log(WLR_DEBUG, "Shader program: %u", shader->base.program);

  shader->base.posLoc = glGetAttribLocation(shader->base.program, "aPos");
  shader->base.uvLoc = glGetAttribLocation(shader->base.program, "aUV");

  shader->textureLoc =
      glGetUniformLocation(shader->base.program, "spriteTexture");

  shader->base.projectionLoc =
      glGetUniformLocation(shader->base.program, "uProjection");
}

void background_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                              int width, int height) {
  background_shader_t *shader = &r->backgroundShader;

  if (game->background.texture == 0) {
    return;
  }

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  // Normalized projection (0.0 - 1.0)
  mat4 projection;
  glm_ortho(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // Texture
  glBindTexture(GL_TEXTURE_2D, game->background.texture);
  glUniform1i(shader->textureLoc, 0);

  // Draw fullscreen quad
  glDrawArrays(GL_TRIANGLES, 0, 6);

  glDisableVertexAttribArray(shader->base.posLoc);
  glDisableVertexAttribArray(shader->base.uvLoc);

  glBindTexture(GL_TEXTURE_2D, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
