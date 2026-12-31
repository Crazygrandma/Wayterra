#include "renderers/debug_renderer.h"
#include "game_internal.h"
#include "renderer_utils.h"

#include <wlr/util/log.h>

void init_debug_shader(debug_shader_t *shader) {
  shader->base.program = create_shader_program_from_files(
      "src/shaders/vertex.glsl", "src/shaders/debug.glsl");

  if (!shader->base.program) {
    wlr_log(WLR_ERROR, "Failed to create debug shader program");
    return;
  }

  wlr_log(WLR_DEBUG, "Debug shader program: %u", shader->base.program);

  shader->base.posLoc = glGetAttribLocation(shader->base.program, "aPos");

  shader->base.projectionLoc =
      glGetUniformLocation(shader->base.program, "uProjection");

  shader->base.viewLoc = glGetUniformLocation(shader->base.program, "uView");

  shader->base.modelLoc = glGetUniformLocation(shader->base.program, "uModel");
}

static void draw_collider(wayterra_renderer_t *r, debug_shader_t *shader,
                          const transform_component_t *transform,
                          const collider_component_t *collider) {
  mat4 model;
  glm_mat4_identity(model);

  vec3 position = {transform->x + collider->x, transform->y + collider->y,
                   0.0f};

  vec3 scale = {collider->width, collider->height, 1.0f};

  glm_translate(model, position);
  glm_scale(model, scale);

  glUniformMatrix4fv(shader->base.modelLoc, 1, GL_FALSE,
                     (const GLfloat *)model);

  glDrawArrays(GL_TRIANGLES, 0, 6);
}

void debug_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                         game_object_t *object, int width, int height) {
  debug_shader_t *shader = &r->debugShader;

  glUseProgram(shader->base.program);
  setup_vertex_attributes(r->vbo, &shader->base);

  mat4 projection;
  glm_ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f, projection);

  glUniformMatrix4fv(shader->base.projectionLoc, 1, GL_FALSE,
                     (const GLfloat *)projection);

  mat4 view;
  camera_get_view_matrix(&game->camera, view, width, height);

  glUniformMatrix4fv(shader->base.viewLoc, 1, GL_FALSE, (const GLfloat *)view);

  component_t *transform =
      game_object_get_component(object, COMPONENT_TRANSFORM);

  component_t *collider = game_object_get_component(object, COMPONENT_COLLIDER);

  if (!transform || !collider) {
    return;
  }

  draw_collider(r, shader, &transform->data.transform,
                &collider->data.collider);

  glDisableVertexAttribArray(shader->base.posLoc);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glUseProgram(0);
}
