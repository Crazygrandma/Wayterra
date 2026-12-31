#ifndef DEBUG_RENDERER_H
#define DEBUG_RENDERER_H

#include "renderer.h"

void init_debug_shader(debug_shader_t *shader);

void debug_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                         game_object_t *object, int width, int height);

#endif
