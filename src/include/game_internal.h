#ifndef WAYTERRA_GAME_INTERNAL_H
#define WAYTERRA_GAME_INTERNAL_H

#include "game.h"

component_t *game_object_get_component(game_object_t *object,
                                       component_type_t type);

component_t *game_object_add_component(game_object_t *object,
                                       component_type_t type);

game_object_t *game_scene_add_object(game_scene_t *scene);

#endif
