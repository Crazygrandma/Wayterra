#ifndef CONFIG_H
#define CONFIG_H

#include <wlr/types/wlr_keyboard.h>

#define PLAYER_SPEED 100
// Edit to change how quickly horizontal velocity reaches PLAYER_SPEED
#define PLAYER_ACCEL 2400

// Edit to change gravity strength (pixels per second^2, y grows downward)
#define GRAVITY_SPEED 200

// Edit to change the modifier key
// WlR_MODIFIER_LOGO = Windows key
// WLR_MODIFIER_Alt = Alt key
#define MODIFIER_KEY WLR_MODIFIER_ALT
#define USER_KEYMAP "de"
#define KEY_REPEAT_RATE 50
#define KEY_REPEAT_DELAY 180
#endif
