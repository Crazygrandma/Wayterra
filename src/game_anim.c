#include "game_anim.h"
#include "game_internal.h"
#include <stdio.h>

static void animation_update(animation_params_t *anim, float deltaTime) {
  if (anim == NULL) {
    return;
  }

  if (!anim->enabled) {
    anim->currentFrame = 0;
    anim->frameTimer = 0.0f;
    return;
  }

  if (anim->frameCount <= 1) {
    anim->currentFrame = 0;
    return;
  }

  anim->frameTimer += deltaTime;

  while (anim->frameTimer >= anim->frameDuration) {
    anim->frameTimer -= anim->frameDuration;

    anim->currentFrame++;

    if (anim->currentFrame >= anim->frameCount) {
      anim->currentFrame = 0;
    }
  }
}

void animation_system_update(wayterra_game_t *game, float delta_time) {
  if (!game) {
    return;
  }

  for (size_t i = 0; i < game->scene.count; i++) {
    game_object_t *object = &game->scene.objects[i];

    component_t *component =
        game_object_get_component(object, COMPONENT_ANIMATION);

    if (!component) {
      continue;
    }

    animation_component_t *animation = &component->data.animation;

    animation_update(&animation->params, delta_time);
  }
}

void animation_set_type(animation_component_t *animation,
                        animation_type_t type) {
  animation->params.row = type.row;
  animation->params.frameCount = type.frameCount;
  animation->params.frameDuration = type.frameDuration;

  animation->params.currentFrame = 0;
  animation->params.frameTimer = 0.0f;
}

void animation_start(animation_params_t *params) {
  if (!params) {
    return;
  }

  params->currentFrame = 0;
  params->frameTimer = 0.0f;
  params->enabled = true;
}

void animation_stop(animation_params_t *params) {
  if (!params) {
    return;
  }

  params->enabled = false;
  params->currentFrame = 0;
  params->frameTimer = 0.0f;
}
