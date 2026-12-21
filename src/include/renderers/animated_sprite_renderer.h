#include "renderer.h"

void init_animated_sprite_shader(animated_sprite_shader_t *shader);
void animated_sprite_renderer_draw(wayterra_renderer_t *r,
                                   wayterra_game_t *game, game_object_t *object,
                                   int width, int height);
