#include "renderer.h"

void init_tilemap_shader(tilemap_shader_t *shader);
void tilemap_renderer_draw(wayterra_renderer_t *r, wayterra_game_t *game,
                           game_object_t *object, int width, int height);
