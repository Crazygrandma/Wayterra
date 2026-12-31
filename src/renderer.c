#include "renderer.h"
#include "game_internal.h"
#include "game_scene.h"
#include "gl_utils.h"
#include <wlr/util/log.h>

#include "renderers/animated_sprite_renderer.h"
#include "renderers/background_renderer.h"
#include "renderers/debug_renderer.h"
#include "renderers/sprite_renderer.h"
#include "renderers/tilemap_renderer.h"

static const float quadVertices[] = {// Position (x, y)                 // UV
                                     // Top-left
                                     0.0f, 0.0f, 0.0f, 0.0f,
                                     // Top-right
                                     1.0f, 0.0f, 1.0f, 0.0f,
                                     // Bottom-right
                                     1.0f, 1.0f, 1.0f, 1.0f,

                                     // Top-left
                                     0.0f, 0.0f, 0.0f, 0.0f,
                                     // Bottom-right
                                     1.0f, 1.0f, 1.0f, 1.0f,
                                     // Bottom-left
                                     0.0f, 1.0f, 0.0f, 1.0f};

static void init_vertex_buffer(wayterra_renderer_t *r) {
  wlr_log(WLR_DEBUG, "Creating vertex buffer");
  glGenBuffers(1, &r->vbo);

  glBindBuffer(GL_ARRAY_BUFFER, r->vbo);

  glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices,
               GL_STATIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

static void init_textures(wayterra_renderer_t *r, wayterra_game_t *game) {
  for (size_t i = 0; i < game->scene.count; i++) {
    game_object_t *object = &game->scene.objects[i];

    // Static sprite texture
    component_t *sprite = game_object_get_component(object, COMPONENT_SPRITE);

    if (sprite) {
      sprite_component_t *data = &sprite->data.sprite;

      if (data->texture == 0 && data->texturePath != NULL) {
        data->texture = load_texture(data->texturePath);
      }
    }

    // Animated sprite texture
    component_t *animation =
        game_object_get_component(object, COMPONENT_ANIMATION);

    if (animation) {
      animation_component_t *data = &animation->data.animation;

      if (data->texture == 0 && data->texturePath != NULL) {
        data->texture = load_texture(data->texturePath);
      }
    }
    // Tilemap texture
    component_t *tilemap = game_object_get_component(object, COMPONENT_TILEMAP);

    if (tilemap) {
      tilemap_component_t *data = &tilemap->data.tilemap;

      if (data->texture == 0 && data->texturePath != NULL) {
        data->texture = load_texture(data->texturePath);
      }
    }
  }
}

static bool initialize_shaders(wayterra_renderer_t *r) {
  init_sprite_shader(&r->spriteShader);
  init_animated_sprite_shader(&r->animatedSpriteShader);
  init_tilemap_shader(&r->tilemapShader);
  init_debug_shader(&r->debugShader);

  return r->spriteShader.base.program && r->animatedSpriteShader.base.program &&
         r->tilemapShader.base.program && r->debugShader.base.program;
}
void initialize_renderer(wayterra_renderer_t *r, wayterra_game_t *game) {
  wlr_log(WLR_DEBUG, "Initializing renderer");

  if (!initialize_shaders(r)) {
    wlr_log(WLR_ERROR, "Failed to initialize shaders");
    return;
  }

  init_vertex_buffer(r);
  init_textures(r, game);

  r->initialized = true;
}
static void render_game_object(wayterra_renderer_t *r, wayterra_game_t *game,
                               game_object_t *object, int width, int height) {

  switch (object->render_type) {
  case RENDER_TYPE_SPRITE:
    sprite_renderer_draw(r, game, object, width, height);
    break;

  case RENDER_TYPE_ANIMATED_SPRITE:
    animated_sprite_renderer_draw(r, game, object, width, height);
    break;

  case RENDER_TYPE_TILEMAP:
    tilemap_renderer_draw(r, game, object, width, height);
    break;

  case RENDER_TYPE_NONE:
  default:
    break;
  }

  // debug_renderer_draw(r, game, object, width, height);
}
void renderer_draw_frame(wayterra_renderer_t *r, wayterra_game_t *game,
                         int width, int height) {
  if (!r->initialized) {
    initialize_renderer(r, game);
  }

  if (!r->initialized) {
    wlr_log(WLR_ERROR, "Renderer initialization failed; skipping frame");
    return;
  }

  glViewport(0, 0, width, height);

  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);

  glClearColor(0.2f, 0.2f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // background_renderer_draw(r, game, width, height);

  for (size_t i = 0; i < game->scene.count; i++) {
    game_object_t *object = &game->scene.objects[i];

    render_game_object(r, game, object, width, height);
  }
}
