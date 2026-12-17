#include "renderer.h"
#include "game_internal.h"
#include "gl_utils.h"
#include <wlr/util/log.h>

#include "renderers/animated_sprite_renderer.h"
#include "renderers/background_renderer.h"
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
  // Load tilemap texture separately.
  // if (game->tilemapSprite.texture == 0 &&
  //     game->tilemapSprite.texturePath != NULL) {
  //   game->tilemapSprite.texture =
  //   load_texture(game->tilemapSprite.texturePath);
  // }

  // Load game background texture

  if (game->background.texture == 0 && game->background.texturePath != NULL) {
    game->background.texture = load_texture(game->background.texturePath);
  }

  // // Load scene object textures.
  // for (size_t i = 0; i < game->scene.count; i++) {
  //   game_object_t *object = &game->scene.objects[i];
  //   sprite_t *sprite = NULL;
  //
  //   switch (object->type) {
  //   case GAME_OBJECT_SPRITE:
  //     sprite = &object->data.sprite.sprite;
  //     break;
  //
  //   case GAME_OBJECT_ANIMATED_SPRITE:
  //     sprite = &object->data.animated_sprite.sprite;
  //     break;
  //
  //   case GAME_OBJECT_TILE:
  //     continue;
  //   }
  //
  //   if (sprite == NULL || sprite->texturePath == NULL) {
  //     continue;
  //   }
  //
  //   sprite->texture = load_texture(sprite->texturePath);
  // }
}

void initialize_renderer(wayterra_renderer_t *r, wayterra_game_t *game) {
  wlr_log(WLR_DEBUG, "Initializing renderer");

  init_sprite_shader(&r->spriteShader);
  // init_animated_sprite_shader(&r->animatedSpriteShader);
  // init_tilemap_shader(&r->tilemapShader);
  init_background_shader(&r->backgroundShader);

  if (!r->spriteShader.base.program) {
    return;
  }
  // if (!r->animatedSpriteShader.base.program) {
  //   return;
  // }
  // if (!r->tilemapShader.base.program) {
  //   return;
  // }
  if (!r->backgroundShader.base.program) {
    return;
  }

  init_vertex_buffer(r);
  init_textures(r, game);

  r->initialized = true;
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
  glClearColor(0.298f, 0.267f, 0.650f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  background_renderer_draw(r, game, width, height);
  // for (size_t i = 0; i < game->scene.count; i++) {
  //
  //   game_object_t *object = &game->scene.objects[i];
  //
  //   component_t *material =
  //       game_object_get_component(object, COMPONENT_MATERIAL);
  //
  //   if (!material)
  //     continue;
  //
  //   switch (material->data.material.type) {
  //   case MATERIAL_SPRITE:
  //     sprite_renderer_draw(r, game, object, width, height);
  //     break;
  //
  //   case MATERIAL_ANIMATED_SPRITE:
  //     // animated_sprite_renderer_draw(r, object);
  //     break;
  //
  //   case MATERIAL_TILEMAP:
  //     // tilemap_renderer_draw(r, object);
  //     break;
  //   }
  // }
  // tilemap_renderer_draw(r, game, width, height);
  //  animated_sprite_renderer_draw(r, game, width, height);
}
