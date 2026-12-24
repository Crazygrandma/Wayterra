#include "game_anim.h"
#include <stdio.h>

void animation_update(animation_params_t *anim, float deltaTime) {
  if (!anim->enabled || anim->frameCount <= 1) {
    return;
  }

  anim->frameTimer += deltaTime;

  if (anim->frameTimer >= anim->frameDuration) {
    anim->frameTimer -= anim->frameDuration;

    anim->currentFrame++;

    if (anim->currentFrame >= anim->frameCount) {
      anim->currentFrame = 0;
    }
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
