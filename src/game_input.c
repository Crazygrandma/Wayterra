#include "game_input.h"
#include "config.h"

static void update_player_animation(wayterra_game_t *game) {
  // if (game == NULL || game->player == NULL) {
  //   return;
  // }
  //
  // animated_sprite_t *sprite = &game->player->sprite;
  //
  // // Face the direction of movement.
  // if (game->move_left) {
  //   sprite->sprite.inverted = true;
  // } else if (game->move_right) {
  //   sprite->sprite.inverted = false;
  // }
  //
  // bool walking = game->move_left || game->move_right;
  //
  // if (walking) {
  //   if (sprite->animation.row != 1 || !sprite->animation.enabled) {
  //     sprite->animation.row = 1;
  //     sprite->animation.frameCount = 6;
  //     sprite->animation.currentFrame = 0;
  //     sprite->animation.enabled = true;
  //   }
  // } else {
  //   if (sprite->animation.row != 0 || sprite->animation.enabled) {
  //     sprite->animation.row = 0;
  //     sprite->animation.frameCount = 3;
  //     sprite->animation.currentFrame = 0;
  //     sprite->animation.enabled = false;
  //   }
  // }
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

  default:
    return false;
  }

  update_player_animation(game);
  return true;
}
