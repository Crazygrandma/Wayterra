#include "renderer.h"

void init_sprite_shader(sprite_shader_t *shader);
void sprite_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                          game_object_t *object, int width, int height);
