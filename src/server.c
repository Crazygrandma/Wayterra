#include <stdio.h>  // perror()
#include <stdlib.h> // setenv()
#include <unistd.h> // fork(), execl()
#include <wayland-server-core.h>
#include <wayland-server-protocol.h>
#include <wlr/backend.h>

#include "clients.h"
#include "error.h"
#include "input.h"
#include "output.h"
#include "pointer.h"
#include "server.h"
#include <wlr/render/allocator.h>
#include <wlr/render/gles2.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/types/wlr_layer_shell_v1.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/util/log.h>

#define GAME_TICK_HZ 60
#define GAME_DT (1.0 / GAME_TICK_HZ)

static double get_time(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

static int game_tick(void *data) {
  wayterra_server_t *server = data;
  double now = get_time();

  if (!server->tick_initialized) {
    server->last_tick_time = now;
    server->tick_initialized = true;
  }

  server->tick_accumulator += now - server->last_tick_time;
  server->last_tick_time = now;

  /* Cap so a stalled event loop doesn't trigger a catch-up avalanche */
  if (server->tick_accumulator > 0.25) {
    server->tick_accumulator = 0.25;
  }

  bool advanced = false;
  while (server->tick_accumulator >= GAME_DT) {
    game_update(&server->game, GAME_DT);
    server->tick_accumulator -= GAME_DT;
    advanced = true;
  }

  if (advanced) {
    update_movement(server);

    wayterra_output_t *output;
    wl_list_for_each(output, &server->outputs, link) {
      wlr_output_schedule_frame(output->wlr_output);
    }
  }

  wl_event_source_timer_update(server->game_timer, (int)(GAME_DT * 1000));
  return 0;
}

void setup(wayterra_server_t *server) {
  /* Logging */
  wlr_log_init(WLR_SILENT, NULL);

  /* Wayland display */
  server->wl_display = wl_display_create();
  if (!server->wl_display) {
    die("Could not create display");
  }

  server->event_loop = wl_display_get_event_loop(server->wl_display);

  /* Backend */
  server->backend = wlr_backend_autocreate(server->event_loop, NULL);
  if (!server->backend) {
    die("Could not create backend");
  }

  /* Renderer */
  server->renderer = wlr_renderer_autocreate(server->backend);
  if (!server->renderer) {
    die("Could not create renderer");
  }

  if (!wlr_renderer_is_gles2(server->renderer)) {
    wlr_log(WLR_ERROR, "Need a GLES2 renderer for game rendering");
    return;
  }

  if (!wlr_renderer_init_wl_display(server->renderer, server->wl_display)) {
    die("Could not initialise wl_shm, linux_dmabuf");
  }

  /* Allocator */
  server->allocator =
      wlr_allocator_autocreate(server->backend, server->renderer);

  if (!server->allocator) {
    die("Could not create allocator");
  }

  /* Wayland globals */
  wlr_compositor_create(server->wl_display, 5, server->renderer);

  wlr_subcompositor_create(server->wl_display);
  wlr_data_device_manager_create(server->wl_display);

  // server->decoration_manager =
  // wlr_xdg_decoration_manager_v1_create(server->wl_display);
  //
  // server->new_xdg_decoration.notify = server_new_xdg_decoration;
  // wl_signal_add(
  //         &server->decoration_manager->events.new_toplevel_decoration,
  //         &server->new_xdg_decoration
  //         );
  /* Output */
  server->output_layout = wlr_output_layout_create(server->wl_display);

  wl_list_init(&server->outputs);

  server->new_output.notify = server_new_output;

  wl_signal_add(&server->backend->events.new_output, &server->new_output);

  /* Input */
  wl_list_init(&server->keyboards);

  server->new_input.notify = server_new_input;

  wl_signal_add(&server->backend->events.new_input, &server->new_input);

  server->seat = wlr_seat_create(server->wl_display, "seat0");

  /*
   * Creates a cursor, which is a wlroots utility for tracking the cursor
   * image shown on screen.
   */
  server->cursor = wlr_cursor_create();
  wlr_cursor_attach_output_layout(server->cursor, server->output_layout);

  /* Creates an xcursor manager, another wlroots utility which loads up
   * Xcursor themes to source cursor images from and makes sure that cursor
   * images are available at all scale factors on the screen (necessary for
   * HiDPI support). */
  server->cursor_mgr = wlr_xcursor_manager_create("Bibata-Modern-Ice", 24);
  wlr_xcursor_manager_load(server->cursor_mgr, 1);

  server->cursor_mode = WAYTERRA_CURSOR_PASSTHROUGH;
  server->cursor_motion.notify = server_cursor_motion;
  wl_signal_add(&server->cursor->events.motion, &server->cursor_motion);
  server->cursor_motion_absolute.notify = server_cursor_motion_absolute;
  wl_signal_add(&server->cursor->events.motion_absolute,
                &server->cursor_motion_absolute);
  server->cursor_button.notify = server_cursor_button;
  wl_signal_add(&server->cursor->events.button, &server->cursor_button);
  server->cursor_axis.notify = server_cursor_axis;
  wl_signal_add(&server->cursor->events.axis, &server->cursor_axis);
  server->cursor_frame.notify = server_cursor_frame;
  wl_signal_add(&server->cursor->events.frame, &server->cursor_frame);

  /* Scene graph */
  server->scene = wlr_scene_create();

  server->scene_layout =
      wlr_scene_attach_output_layout(server->scene, server->output_layout);
  /* XDG shell */
  wl_list_init(&server->toplevels);
  wl_list_init(&server->layer_surfaces);

  server->xdg_shell = wlr_xdg_shell_create(server->wl_display, 3);

  server->layer_shell = wlr_layer_shell_v1_create(server->wl_display, 4);

  server->new_layer_surface.notify = server_new_layer_surface;
  wl_signal_add(&server->layer_shell->events.new_surface,
                &server->new_layer_surface);

  server->new_xdg_popup.notify = server_new_xdg_popup;
  wl_signal_add(&server->xdg_shell->events.new_popup, &server->new_xdg_popup);

  server->new_xdg_toplevel.notify = server_new_xdg_toplevel;

  wl_signal_add(&server->xdg_shell->events.new_toplevel,
                &server->new_xdg_toplevel);

  // Init wayterra game
  game_init(&server->game);

  // Start the game timer
  server->game_timer =
      wl_event_loop_add_timer(server->event_loop, game_tick, server);

  wl_event_source_timer_update(server->game_timer, (int)(GAME_DT * 1000));
}

void run(wayterra_server_t *server) {
  /* Create Wayland socket */
  const char *socket = wl_display_add_socket_auto(server->wl_display);

  if (!socket)
    die("startup: wl_display_add_socket_auto");

  wlr_log(WLR_INFO, "WAYLAND_DISPLAY=%s", socket);

  setenv("WAYLAND_DISPLAY", socket, true);

  /* Start backend (enumerates outputs/inputs, takes DRM master, etc.) */
  if (!wlr_backend_start(server->backend))
    die("startup: wlr_backend_start");

  /* Enter event loop (blocks until compositor exits) */
  wl_display_run(server->wl_display);
}

void cleanup(wayterra_server_t *server) {
  /* Remove all connected clients */
  wl_display_destroy_clients(server->wl_display);

  wl_list_remove(&server->cursor_motion.link);
  wl_list_remove(&server->cursor_motion_absolute.link);
  wl_list_remove(&server->new_xdg_toplevel.link);
  wl_list_remove(&server->new_layer_surface.link);
  wl_list_remove(&server->new_input.link);
  wl_list_remove(&server->new_output.link);
  wl_list_remove(&server->new_xdg_popup.link);

  /* Destroy per-output resources */
  wayterra_output_t *output, *tmp;
  wl_list_for_each_safe(output, tmp, &server->outputs, link) {
    if (output->gameframebuffer) {
      wlr_buffer_drop(output->gameframebuffer);
      output->gameframebuffer = NULL;
    }

    /* Detach from the outputs first: the backend destroys them
     * below, which would otherwise invoke listeners pointing at
     * already freed memory. output_destroy() does the same when an
     * output disappears at runtime. */
    wl_list_remove(&output->frame.link);
    wl_list_remove(&output->request_state.link);
    wl_list_remove(&output->destroy.link);

    wl_list_remove(&output->link);
    free(output);
  }

  /* Destroy scene graph */
  if (server->scene)
    wlr_scene_node_destroy(&server->scene->tree.node);

  /* Destroy allocator */
  if (server->allocator)
    wlr_allocator_destroy(server->allocator);

  if (server->renderer)
    wlr_renderer_destroy(server->renderer);

  /* Destroy backend */
  if (server->backend)
    wlr_backend_destroy(server->backend);

  /* Destroy display */
  if (server->wl_display)
    wl_display_destroy(server->wl_display);
}
