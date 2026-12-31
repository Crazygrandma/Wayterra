#include "game_anim.h"
#include "game_internal.h"
#include "game_scene.h"
#include <stdio.h>

void animation_update(animation_t *animation, game_object_t *object,
                      float delta_time) {
  if (!animation || !animation->playing) {
    return;
  }

  animation->timer += delta_time;
  while (animation->current_keyframe < animation->keyframe_count) {
    animation_keyframe_t *keyframe =
        &animation->keyframes[animation->current_keyframe];

    if (animation->timer < keyframe->time) {
      break;
    }

    // If keyframe time has been reached use callback
    if (keyframe->callback) {
      keyframe->callback(object);
    }

    // Adavnce to next keyframe
    animation->current_keyframe++;
  }

  if (animation->current_keyframe >= animation->keyframe_count) {
    animation->playing = false;
  }
}

void animation_params_update(animation_params_t *params, float delta_time) {
  if (!params || !params->enabled) {
    return;
  }

  if (params->frameCount <= 1) {
    return;
  }

  params->frameTimer += delta_time;

  while (params->frameTimer >= params->frameDuration) {
    params->frameTimer -= params->frameDuration;

    if (params->currentFrame < params->frameCount - 1) {
      params->currentFrame++;
    } else if (params->looping) {
      params->currentFrame = 0;
    } else {
      // Stay on the last frame
      params->enabled = false;
      params->frameTimer = 0.0f;
      break;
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

    animation_update(&animation->timeline, object, delta_time);
    // Update sprite animation
    animation_params_update(&animation->params, delta_time);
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
  params->frameTimer = 0.0f;
}

void animation_reset(animation_params_t *params) {
  if (!params) {
    return;
  }

  params->currentFrame = 0;
  params->frameTimer = 0.0f;
}

void start_sprite_animation(game_object_t *object) {
  component_t *component =
      game_object_get_component(object, COMPONENT_ANIMATION);

  if (!component) {
    return;
  }

  animation_start(&component->data.animation.params);
}

void stop_sprite_animation(game_object_t *object) {
  component_t *component =
      game_object_get_component(object, COMPONENT_ANIMATION);

  if (!component) {
    return;
  }

  animation_stop(&component->data.animation.params);
}
