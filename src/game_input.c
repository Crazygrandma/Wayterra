#include "game_input.h"
#include "game_anim.h"
#include "game_internal.h"
#include "server.h"
#include <stdbool.h>

static void update_player_animation(wayterra_game_t *game) {
  if (game == NULL || game->player == NULL) {
    return;
  }

  component_t *component =
      game_object_get_component(game->player, COMPONENT_ANIMATION);

  if (component == NULL) {
    return;
  }

  animation_component_t *animation = &component->data.animation;
  animation_params_t *params = &animation->params;

  // Update facing direction
  if (game->move_left) {
    params->inverted = true;
  } else if (game->move_right) {
    params->inverted = false;
  }

  bool walking = game->move_left || game->move_right;

  // Switch animation only when necessary
  if (walking && params->row != PLAYER_WALK.row) {
    animation_set_type(animation, PLAYER_WALK);
  } else if (!walking && params->row != PLAYER_IDLE.row) {
    animation_set_type(animation, PLAYER_IDLE);
  }
}
void game_handle_zoom(wayterra_game_t *game, float direction) {
  if (game == NULL) {
    return;
  }

  game->camera.zoom += direction * 0.1f;

  if (game->camera.zoom < 0.3f) {
    game->camera.zoom = 0.3f;
  }

  if (game->camera.zoom > 8.0f) {
    game->camera.zoom = 8.0f;
  }
}

bool game_handle_key(wayterra_game_t *game, xkb_keysym_t key,
                     enum wl_keyboard_key_state state) {
  if (game == NULL) {
    return false;
  }

  bool pressed = state == WL_KEYBOARD_KEY_STATE_PRESSED;

  switch (key) {
  case XKB_KEY_a:
  case XKB_KEY_A:
    game->move_left = pressed;
    break;

  case XKB_KEY_d:
  case XKB_KEY_D:
    game->move_right = pressed;
    break;

  case XKB_KEY_w:
  case XKB_KEY_W:
    game->move_up = pressed;
    break;

  case XKB_KEY_s:
  case XKB_KEY_S:
    game->move_down = pressed;
    break;

    // ZOOM MODIFIER
  case XKB_KEY_Control_L:
  case XKB_KEY_Control_R:
    game->zoom_modifier = pressed;
    break;

  default:
    return false;
  }

  update_player_animation(game);
  return true;
}
