#include "game_scene.h"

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
void animation_update(animation_params_t *anim, float deltaTime);

void animation_set_type(animation_component_t *animation,
                        animation_type_t type);
