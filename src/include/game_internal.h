#ifndef WAYTERRA_GAME_INTERNAL_H
#define WAYTERRA_GAME_INTERNAL_H

#include "game.h"

component_t *game_object_get_component(game_object_t *object,
                                       component_type_t type);

component_t *game_object_add_component(game_object_t *object,
                                       component_type_t type);

game_object_t *game_scene_add_object(game_scene_t *scene);

tile_t *game_add_tile(wayterra_game_t *game, transform_t transform,
                      sprite_t sprite, int id);

player_t *game_add_player(wayterra_game_t *game, transform_t transform,
                          sprite_t sprite, animation_t animation);

animated_sprite_t *game_add_animated_sprite(wayterra_game_t *game,
                                            transform_t transform,
                                            sprite_t sprite,
                                            animation_t animation);

game_sprite_t *game_add_sprite(wayterra_game_t *game, transform_t transform,
                               sprite_t sprite);

#endif
