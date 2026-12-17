#include "renderers/sprite_renderer.h"
#include "game_internal.h"
#include "game_scene.h"
#include "renderer_utils.h"

#include <wlr/util/log.h>

void init_sprite_shader(sprite_shader_t *shader) {
  shader->base.program = create_shader_program_from_files(
      "src/shaders/vertex.glsl", "src/shaders/sprite.glsl");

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

  shader->base.viewLoc = glGetUniformLocation(shader->base.program, "uView");

  shader->base.modelLoc = glGetUniformLocation(shader->base.program, "uModel");
}

static void draw_sprite(wayterra_renderer_t *r, sprite_shader_t *shader,
                        const transform_component_t *transform,
                        const sprite_component_t *sprite) {
  if (sprite->sprite.texture == 0) {
    return;
  }

  mat4 model;
  glm_mat4_identity(model);

  vec3 position = {transform->x, transform->y, 0.0f};

  vec3 scale = {transform->width, transform->height, 1.0f};

  glm_translate(model, position);
  glm_scale(model, scale);

  glUniformMatrix4fv(shader->base.modelLoc, 1, GL_FALSE,
                     (const GLfloat *)model);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, sprite->sprite.texture);
  glUniform1i(shader->textureLoc, 0);

  glDrawArrays(GL_TRIANGLES, 0, 6);
}

void sprite_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                          game_object_t *object, int width, int height) {
  sprite_shader_t *shader = &r->spriteShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  // Projection matrix
  mat4 projection;
  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // View matrix
  mat4 view;
  glm_mat4_identity(view);

  float scale = game->cameraZoom;
  vec3 zoom = {scale, scale, 1.0f};
  glm_scale(view, zoom);

  // Center camera on player
  if (game->player != NULL) {
    vec3 camera_offset = {
        width / (2.0f * scale) - game->player->x - game->player->width / 2.0f,
        height / (2.0f * scale) - game->player->y - game->player->height / 2.0f,
        0.0f};

    glm_translate(view, camera_offset);
  }

  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  component_t *transform =
      game_object_get_component(object, COMPONENT_TRANSFORM);

  component_t *sprite = game_object_get_component(object, COMPONENT_SPRITE);

  if (!transform || !sprite) {
    return;
  }

  draw_sprite(r, shader, &transform->data.transform, &sprite->data.sprite);
  glDisable(GL_BLEND);

  glDisableVertexAttribArray(shader->base.posLoc);
  glDisableVertexAttribArray(shader->base.uvLoc);

  glBindTexture(GL_TEXTURE_2D, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
