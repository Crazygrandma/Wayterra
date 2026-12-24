#include "renderers/animated_sprite_renderer.h"
#include "game_internal.h"
#include "renderer.h"
#include "renderer_utils.h"
#include <wlr/util/log.h>

void init_animated_sprite_shader(animated_sprite_shader_t *shader) {
  wlr_log(WLR_DEBUG, "Initializing animated sprite shader");

  shader->base.program = create_shader_program_from_files(
      "src/shaders/vertex.glsl", "src/shaders/spriteAnimation.glsl");

  if (!shader->base.program) {
    wlr_log(WLR_ERROR, "Failed to create shader program");
    return;
  }

  wlr_log(WLR_DEBUG, "Shader program: %u", shader->base.program);

  // Attributes
  shader->base.posLoc = glGetAttribLocation(shader->base.program, "aPos");
  shader->base.uvLoc = glGetAttribLocation(shader->base.program, "aUV");

  // Matrices
  shader->base.projectionLoc =
      glGetUniformLocation(shader->base.program, "uProjection");

  shader->base.viewLoc = glGetUniformLocation(shader->base.program, "uView");

  shader->base.modelLoc = glGetUniformLocation(shader->base.program, "uModel");

  // Spritesheet texture
  shader->loc_animationTexture =
      glGetUniformLocation(shader->base.program, "uTexture");

  // Animation parameters
  shader->loc_currentFrame =
      glGetUniformLocation(shader->base.program, "uCurrentFrame");

  shader->loc_row = glGetUniformLocation(shader->base.program, "uRow");

  shader->loc_framesPerRow =
      glGetUniformLocation(shader->base.program, "uFramesPerRow");

  shader->loc_rowCount =
      glGetUniformLocation(shader->base.program, "uRowCount");

  // Rendering
  shader->loc_inverted =
      glGetUniformLocation(shader->base.program, "uInverted");
}

static void draw_animated_sprite(wayterra_renderer_t *r,
                                 animated_sprite_shader_t *shader,
                                 const transform_component_t *transform,
                                 const animation_component_t *animation) {

  const animation_params_t *params = &animation->params;

  if (!params->enabled || animation->texture == 0) {
    return;
  }

  // Model matrix
  mat4 model;
  glm_mat4_identity(model);

  vec3 position = {transform->x, transform->y, 1.0f};
  vec3 scale = {transform->width, transform->height, 0.0f};

  glm_translate(model, position);
  glm_scale(model, scale);

  glUniformMatrix4fv(shader->base.modelLoc, 1, GL_FALSE,
                     (const GLfloat *)model);

  // Spritesheet texture
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, animation->texture);
  glUniform1i(shader->loc_animationTexture, 0);

  // Animation parameters
  glUniform1f(shader->loc_currentFrame, (GLfloat)params->currentFrame);
  glUniform1f(shader->loc_row, (GLfloat)params->row);
  glUniform1f(shader->loc_framesPerRow, (GLfloat)params->framesPerRow);
  glUniform1f(shader->loc_rowCount, (GLfloat)params->rowCount);

  glUniform1i(shader->loc_inverted, params->inverted ? GL_TRUE : GL_FALSE);

  glDrawArrays(GL_TRIANGLES, 0, 6);
}

void animated_sprite_renderer_draw(wayterra_renderer_t *r,
                                   wayterra_game_t *game, game_object_t *object,
                                   int width, int height) {

  component_t *transform =
      game_object_get_component(object, COMPONENT_TRANSFORM);

  component_t *animation =
      game_object_get_component(object, COMPONENT_ANIMATION);

  if (!transform || !animation) {
    return;
  }

  animated_sprite_shader_t *shader = &r->animatedSpriteShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  // Projection matrix
  mat4 projection;

  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  // Camera
  mat4 view;

  camera_get_view_matrix(&game->camera, view, width, height);

  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  // Blending
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Draw
  draw_animated_sprite(r, shader, &transform->data.transform,
                       &animation->data.animation);

  glDisableVertexAttribArray(shader->base.posLoc);
  glDisableVertexAttribArray(shader->base.uvLoc);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
