#ifndef SERVER_H
#define SERVER_H

#include "game.h"
#include <GLES2/gl2.h>
#include <wayland-server-core.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_cursor.h>
#include <wlr/types/wlr_data_device.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/types/wlr_subcompositor.h>
#include <wlr/types/wlr_xcursor_manager.h>
#include <wlr/types/wlr_xdg_decoration_v1.h>
#include <wlr/types/wlr_xdg_shell.h>

typedef struct wayterra_output {
  struct wayterra_server *server;
  struct wlr_output *wlr_output;

  struct wl_listener frame;
  struct wl_listener request_state;
  struct wl_listener destroy;
  struct wl_list link;

  struct wlr_buffer *gameframebuffer;
  struct wlr_scene_buffer *game_scene_buffer;

  struct wayterra_renderer *renderer;

} wayterra_output_t;

enum wayterra_cursor_mode {
  WAYTERRA_CURSOR_PASSTHROUGH,
  WAYTERRA_CURSOR_MOVE,
  WAYTERRA_CURSOR_RESIZE,
};

typedef struct wayterra_server {
  struct wl_display *wl_display;
  struct wl_event_loop *event_loop;
  struct wlr_backend *backend;
  struct wlr_renderer *renderer;
  struct wlr_allocator *allocator;
  struct wlr_scene *scene;
  struct wlr_scene_output_layout *scene_layout;
  struct wlr_xdg_decoration_manager_v1 *decoration_manager;

  struct wl_listener new_xdg_decoration;

  struct wlr_xdg_shell *xdg_shell;
  struct wl_listener new_xdg_toplevel;

  struct wl_listener new_xdg_popup;
  struct wl_list toplevels;
  struct wl_list layer_surfaces;

  struct wlr_layer_shell_v1 *layer_shell;

  // CURSOR
  struct wlr_cursor *cursor;
  struct wlr_xcursor_manager *cursor_mgr;
  struct wl_listener cursor_motion;
  struct wl_listener cursor_motion_absolute;
  struct wl_listener cursor_button;
  struct wl_listener cursor_axis;
  struct wl_listener cursor_frame;

  enum wayterra_cursor_mode cursor_mode;
  // INPUT
  struct wlr_seat *seat;
  struct wl_listener new_input;

  struct wl_list keyboards; // wayterra_keyboard_t::link

  struct wayterra_toplevel *grabbed_toplevel;
  double grab_x, grab_y;
  struct wlr_box grab_geobox;
  uint32_t resize_edges;

  struct wlr_output_layout *output_layout;
  struct wl_list outputs;

  struct wl_listener new_output;

  struct wl_listener new_layer_surface;

  wayterra_game_t game;

  struct wl_event_source *game_timer;

  double last_tick_time;
  double tick_accumulator;
  bool tick_initialized;

  // bool move_left;
  // bool move_right;

  /* True while MODIFIER_KEY is held down. Updated by the keyboard
   * handler in input.c, readable from any file that has the server. */
  bool modifier_held;

} wayterra_server_t;

struct wayterra_toplevel {
  struct wl_list link;
  wayterra_server_t *server;
  struct wlr_xdg_toplevel *xdg_toplevel;
  struct wlr_scene_tree *scene_tree;
  struct wl_listener map;
  struct wl_listener unmap;
  struct wl_listener commit;
  struct wl_listener destroy;
  struct wl_listener request_move;
  struct wl_listener request_resize;
  struct wl_listener request_maximize;
  struct wl_listener request_fullscreen;
};

struct wayterra_popup {
  struct wlr_xdg_popup *xdg_popup;
  struct wl_listener commit;
  struct wl_listener destroy;
};

void setup(wayterra_server_t *server);
void run(wayterra_server_t *server);
void cleanup(wayterra_server_t *server);

#endif
