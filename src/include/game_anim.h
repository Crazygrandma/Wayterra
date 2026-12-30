#ifndef WAYTERRA_GAME_ANIM_H
#define WAYTERRA_GAME_ANIM_H

#include "game.h"

typedef struct {
  int row;
  int frameCount;
  float frameDuration;
} animation_type_t;

static const animation_type_t PLAYER_IDLE = {
    .row = 0,
    .frameCount = 3,
    .frameDuration = 0.2f,
};

static const animation_type_t PLAYER_WALK = {
    .row = 1,
    .frameCount = 6,
    .frameDuration = 0.1f,
};

static const animation_type_t PLAYER_JUMP = {
    .row = 3,
    .frameCount = 6,
    .frameDuration = 0.1f,
};

void animation_system_update(wayterra_game_t *game, float delta_time);

void animation_set_type(animation_component_t *animation,
                        animation_type_t type);

void start_sprite_animation(game_object_t *object);

void stop_sprite_animation(game_object_t *object);
#endif
