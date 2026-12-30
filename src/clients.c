#include "clients.h"
#include "server.h"
#include <assert.h>
#include <stdint.h> // uint32_t
#include <stdio.h>  // printf()
#include <stdlib.h>
#include <wayland-util.h>

#include <wlr/types/wlr_layer_shell_v1.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_xdg_shell.h>

void focus_toplevel(struct wayterra_toplevel *toplevel) {
  /* Note: this function only deals with keyboard focus. */

  if (toplevel == NULL) {
    return;
  }

  wayterra_server_t *server = toplevel->server;

  struct wlr_seat *seat = server->seat;
  struct wlr_surface *prev_surface = seat->keyboard_state.focused_surface;
  struct wlr_surface *surface = toplevel->xdg_toplevel->base->surface;
  if (prev_surface == surface) {
    /* Don't re-focus an already focused surface. */
    return;
  }
  if (prev_surface) {
    /*
     * Deactivate the previously focused surface. This lets the client know
     * it no longer has focus and the client will repaint accordingly, e.g.
     * stop displaying a caret.
     */
    struct wlr_xdg_toplevel *prev_toplevel =
        wlr_xdg_toplevel_try_from_wlr_surface(prev_surface);
    if (prev_toplevel != NULL) {
      wlr_xdg_toplevel_set_activated(prev_toplevel, false);
    }
  }
  struct wlr_keyboard *keyboard = wlr_seat_get_keyboard(seat);
  /* Move the toplevel to the front */
  wlr_scene_node_raise_to_top(&toplevel->scene_tree->node);
  wl_list_remove(&toplevel->link);
  wl_list_insert(&server->toplevels, &toplevel->link);
  /* Activate the new surface */
  wlr_xdg_toplevel_set_activated(toplevel->xdg_toplevel, true);
  /*
   * Tell the seat to have the keyboard enter this surface. wlroots will keep
   * track of this and automatically send key events to the appropriate
   * clients without additional work on your part.
   */
  if (keyboard != NULL) {
    wlr_seat_keyboard_notify_enter(seat, surface, keyboard->keycodes,
                                   keyboard->num_keycodes,
                                   &keyboard->modifiers);
  }
}
void layer_surface_map(struct wl_listener *listener, void *data) {
  struct wayterra_layer_surface *layer = wl_container_of(listener, layer, map);

  wl_list_insert(&layer->server->layer_surfaces, &layer->link);
}

void layer_surface_unmap(struct wl_listener *listener, void *data) {
  struct wayterra_layer_surface *layer =
      wl_container_of(listener, layer, unmap);

  wl_list_remove(&layer->link);
  wl_list_init(&layer->link);
}

void layer_surface_destroy(struct wl_listener *listener, void *data) {
  struct wayterra_layer_surface *layer =
      wl_container_of(listener, layer, destroy);

  if (!wl_list_empty(&layer->link)) {
    wl_list_remove(&layer->link);
  }

  wl_list_remove(&layer->map.link);
  wl_list_remove(&layer->unmap.link);
  wl_list_remove(&layer->destroy.link);
  wl_list_remove(&layer->surface_commit.link);

  free(layer);
}

// FIXME, layer surface need proper init for configure event to work
void layer_surface_commit(struct wl_listener *listener, void *data) {
  struct wayterra_layer_surface *layer =
      wl_container_of(listener, layer, surface_commit);

  struct wlr_layer_surface_v1 *surface = layer->layer_surface;

  if (!surface->initialized) {
    return;
  }

  if (!surface->configured) {
    printf("[layer] Sending initial configure\n");

    wlr_layer_surface_v1_configure(surface, 1920, 1080);
    return;
  }

  printf("[layer] Surface configured and committed\n");
}
void server_new_layer_surface(struct wl_listener *listener, void *data) {
  wayterra_server_t *server =
      wl_container_of(listener, server, new_layer_surface);

  struct wlr_layer_surface_v1 *layer_surface = data;

  printf("[clients] requesting new layer surface\n");

  struct wayterra_layer_surface *layer = calloc(1, sizeof(*layer));

  layer->server = server;
  layer->layer_surface = layer_surface;

  /* Create scene representation */
  layer->scene_layer =
      wlr_scene_layer_surface_v1_create(&server->scene->tree, layer_surface);

  /* Store reference to our structure */
  layer->scene_layer->tree->node.data = layer;

  /* Listen to events */
  layer->map.notify = layer_surface_map;
  wl_signal_add(&layer_surface->surface->events.map, &layer->map);

  layer->unmap.notify = layer_surface_unmap;
  wl_signal_add(&layer_surface->surface->events.unmap, &layer->unmap);

  layer->destroy.notify = layer_surface_destroy;
  wl_signal_add(&layer_surface->events.destroy, &layer->destroy);
  //
  layer->surface_commit.notify = layer_surface_commit;
  wl_signal_add(&layer_surface->surface->events.commit, &layer->surface_commit);
}

void server_new_xdg_decoration(struct wl_listener *listener, void *data) {
  struct wlr_xdg_toplevel_decoration_v1 *decoration = data;

  wlr_xdg_toplevel_decoration_v1_set_mode(
      decoration, WLR_XDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE);
}

void xdg_toplevel_map(struct wl_listener *listener, void *data) {
  /* Called when the surface is mapped, or ready to display on-screen. */
  struct wayterra_toplevel *toplevel = wl_container_of(listener, toplevel, map);

  wl_list_insert(&toplevel->server->toplevels, &toplevel->link);

  focus_toplevel(toplevel);
}

void xdg_toplevel_unmap(struct wl_listener *listener, void *data) {
  /* Called when the surface is unmapped, and should no longer be shown. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, unmap);

  // /* Reset the cursor mode if the grabbed toplevel was unmapped. */
  // if (toplevel == toplevel->server->grabbed_toplevel) {
  // 	reset_cursor_mode(toplevel->server);
  // }

  wl_list_remove(&toplevel->link);
}

void xdg_toplevel_commit(struct wl_listener *listener, void *data) {
  /* Called when a new surface state is committed. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, commit);

  if (toplevel->xdg_toplevel->base->initial_commit) {
    /* When an xdg_surface performs an initial commit, the compositor must
     * reply with a configure so the client can map the surface. tinywl
     * configures the xdg_toplevel with 0,0 size to let the client pick the
     * dimensions itself. */
    wlr_xdg_toplevel_set_size(toplevel->xdg_toplevel, 0, 0);
  }
}

void server_new_xdg_toplevel(struct wl_listener *listener, void *data) {
  /* This event is raised when a client creates a new toplevel (application
   * window). */
  wayterra_server_t *server =
      wl_container_of(listener, server, new_xdg_toplevel);
  struct wlr_xdg_toplevel *xdg_toplevel = data;

  printf("[clients] requesting new xdg_toplevel\n");

  /* Allocate a tinywl_toplevel for this surface */
  struct wayterra_toplevel *toplevel = calloc(1, sizeof(*toplevel));
  toplevel->server = server;
  toplevel->xdg_toplevel = xdg_toplevel;
  toplevel->scene_tree = wlr_scene_xdg_surface_create(
      &toplevel->server->scene->tree, xdg_toplevel->base);
  toplevel->scene_tree->node.data = toplevel;
  xdg_toplevel->base->data = toplevel->scene_tree;

  /* Listen to the various events it can emit */
  toplevel->map.notify = xdg_toplevel_map;
  wl_signal_add(&xdg_toplevel->base->surface->events.map, &toplevel->map);
  toplevel->unmap.notify = xdg_toplevel_unmap;
  wl_signal_add(&xdg_toplevel->base->surface->events.unmap, &toplevel->unmap);
  toplevel->commit.notify = xdg_toplevel_commit;
  wl_signal_add(&xdg_toplevel->base->surface->events.commit, &toplevel->commit);
  //
  toplevel->destroy.notify = xdg_toplevel_destroy;
  wl_signal_add(&xdg_toplevel->events.destroy, &toplevel->destroy);
  //
  // /* cotd */
  toplevel->request_move.notify = xdg_toplevel_request_move;
  wl_signal_add(&xdg_toplevel->events.request_move, &toplevel->request_move);
  toplevel->request_resize.notify = xdg_toplevel_request_resize;
  wl_signal_add(&xdg_toplevel->events.request_resize,
                &toplevel->request_resize);
  toplevel->request_maximize.notify = xdg_toplevel_request_maximize;
  wl_signal_add(&xdg_toplevel->events.request_maximize,
                &toplevel->request_maximize);
  toplevel->request_fullscreen.notify = xdg_toplevel_request_fullscreen;
  wl_signal_add(&xdg_toplevel->events.request_fullscreen,
                &toplevel->request_fullscreen);
}

/* Map a resize edge mask to an xcursor name. */
static const char *resize_cursor_from_edges(uint32_t edges) {
  if (edges & WLR_EDGE_TOP) {
    if (edges & WLR_EDGE_RIGHT) {
      return "top_right_corner";
    }
    if (edges & WLR_EDGE_LEFT) {
      return "top_left_corner";
    }
    return "top_side";
  }
  if (edges & WLR_EDGE_BOTTOM) {
    if (edges & WLR_EDGE_RIGHT) {
      return "bottom_right_corner";
    }
    if (edges & WLR_EDGE_LEFT) {
      return "bottom_left_corner";
    }
    return "bottom_side";
  }
  if (edges & WLR_EDGE_RIGHT) {
    return "right_side";
  }
  if (edges & WLR_EDGE_LEFT) {
    return "left_side";
  }
  return "default";
}

void begin_interactive(struct wayterra_toplevel *toplevel,
                       enum wayterra_cursor_mode mode, uint32_t edges) {
  /* This function sets up an interactive move or resize operation, where the
   * compositor stops propegating pointer events to clients and instead
   * consumes them itself, to move or resize windows. */
  wayterra_server_t *server = toplevel->server;

  server->grabbed_toplevel = toplevel;
  server->cursor_mode = mode;

  if (mode == WAYTERRA_CURSOR_MOVE) {
    wlr_cursor_set_xcursor(server->cursor, server->cursor_mgr, "grabbing");
    server->grab_x = server->cursor->x - toplevel->scene_tree->node.x;
    server->grab_y = server->cursor->y - toplevel->scene_tree->node.y;
  } else {
    struct wlr_box *geo_box = &toplevel->xdg_toplevel->base->geometry;

    wlr_cursor_set_xcursor(server->cursor, server->cursor_mgr,
                           resize_cursor_from_edges(edges));

    double border_x = (toplevel->scene_tree->node.x + geo_box->x) +
                      ((edges & WLR_EDGE_RIGHT) ? geo_box->width : 0);
    double border_y = (toplevel->scene_tree->node.y + geo_box->y) +
                      ((edges & WLR_EDGE_BOTTOM) ? geo_box->height : 0);
    server->grab_x = server->cursor->x - border_x;
    server->grab_y = server->cursor->y - border_y;

    server->grab_geobox = *geo_box;
    server->grab_geobox.x += toplevel->scene_tree->node.x;
    server->grab_geobox.y += toplevel->scene_tree->node.y;

    server->resize_edges = edges;
  }
}
void xdg_toplevel_request_move(struct wl_listener *listener, void *data) {
  /* This event is raised when a client would like to begin an interactive
   * move, typically because the user clicked on their client-side
   * decorations. Note that a more sophisticated compositor should check the
   * provided serial against a list of button press serials sent to this
   * client, to prevent the client from requesting this whenever they want. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, request_move);
  begin_interactive(toplevel, WAYTERRA_CURSOR_MOVE, 0);
}

void xdg_toplevel_request_resize(
    struct wl_listener *listener,
    void *
        data) { /* This event is raised when a client would like to begin an
                 * interactive resize, typically because the user clicked on
                 * their client-side decorations. Note that a more sophisticated
                 * compositor should check the provided serial against a list of
                 * button press serials sent to this client, to prevent the
                 * client from requesting this whenever they want. */
  struct wlr_xdg_toplevel_resize_event *event = data;
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, request_resize);
  begin_interactive(toplevel, WAYTERRA_CURSOR_RESIZE, event->edges);
}

void xdg_toplevel_request_maximize(struct wl_listener *listener, void *data) {
  /* This event is raised when a client would like to maximize itself,
   * typically because the user clicked on the maximize button on client-side
   * decorations. tinywl doesn't support maximization, but to conform to
   * xdg-shell protocol we still must send a configure.
   * wlr_xdg_surface_schedule_configure() is used to send an empty reply.
   * However, if the request was sent before an initial commit, we don't do
   * anything and let the client finish the initial surface setup. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, request_maximize);
  if (toplevel->xdg_toplevel->base->initialized) {
    wlr_xdg_surface_schedule_configure(toplevel->xdg_toplevel->base);
  }
}

void xdg_toplevel_request_fullscreen(struct wl_listener *listener, void *data) {
  /* Just as with request_maximize, we must send a configure here. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, request_fullscreen);
  if (toplevel->xdg_toplevel->base->initialized) {
    wlr_xdg_surface_schedule_configure(toplevel->xdg_toplevel->base);
  }
}

void xdg_toplevel_destroy(struct wl_listener *listener, void *data) {
  /* Called when the xdg_toplevel is destroyed. */
  struct wayterra_toplevel *toplevel =
      wl_container_of(listener, toplevel, destroy);

  wl_list_remove(&toplevel->map.link);
  wl_list_remove(&toplevel->unmap.link);
  wl_list_remove(&toplevel->commit.link);
  wl_list_remove(&toplevel->destroy.link);
  wl_list_remove(&toplevel->request_move.link);
  wl_list_remove(&toplevel->request_resize.link);
  wl_list_remove(&toplevel->request_maximize.link);
  wl_list_remove(&toplevel->request_fullscreen.link);

  free(toplevel);
}

void xdg_popup_commit(struct wl_listener *listener, void *data) {
  /* Called when a new surface state is committed. */
  struct wayterra_popup *popup = wl_container_of(listener, popup, commit);

  if (popup->xdg_popup->base->initial_commit) {
    /* When an xdg_surface performs an initial commit, the compositor must
     * reply with a configure so the client can map the surface.
     * tinywl sends an empty configure. A more sophisticated compositor
     * might change an xdg_popup's geometry to ensure it's not positioned
     * off-screen, for example. */
    wlr_xdg_surface_schedule_configure(popup->xdg_popup->base);
  }
}

void xdg_popup_destroy(struct wl_listener *listener, void *data) {
  /* Called when the xdg_popup is destroyed. */
  struct wayterra_popup *popup = wl_container_of(listener, popup, destroy);

  wl_list_remove(&popup->commit.link);
  wl_list_remove(&popup->destroy.link);

  free(popup);
}

void server_new_xdg_popup(struct wl_listener *listener, void *data) {
  /* This event is raised when a client creates a new popup. */
  struct wlr_xdg_popup *xdg_popup = data;

  struct wayterra_popup *popup = calloc(1, sizeof(*popup));
  popup->xdg_popup = xdg_popup;

  /* We must add xdg popups to the scene graph so they get rendered. The
   * wlroots scene graph provides a helper for this, but to use it we must
   * provide the proper parent scene node of the xdg popup. To enable this,
   * we always set the user data field of xdg_surfaces to the corresponding
   * scene node. */
  struct wlr_xdg_surface *parent =
      wlr_xdg_surface_try_from_wlr_surface(xdg_popup->parent);
  assert(parent != NULL);
  struct wlr_scene_tree *parent_tree = parent->data;
  xdg_popup->base->data =
      wlr_scene_xdg_surface_create(parent_tree, xdg_popup->base);

  popup->commit.notify = xdg_popup_commit;
  wl_signal_add(&xdg_popup->base->surface->events.commit, &popup->commit);

  popup->destroy.notify = xdg_popup_destroy;
  wl_signal_add(&xdg_popup->events.destroy, &popup->destroy);
}
