project('wayterra', 'c',
  default_options: ['warning_level=3']
)

add_project_arguments('-DWLR_USE_UNSTABLE', language: 'c')

add_project_arguments(
    '-DWAYTERRA_DATA_DIR="/home/moviemakerhd/dev/wayterra"',
    language: 'c'
)
wlroots = dependency('wlroots-0.20', required: true)
wayland_server = dependency('wayland-server', required: true)
xkbcommon = dependency('xkbcommon', required: true)
libdrm = dependency('libdrm', required: true)
glesv2 = dependency('glesv2', required: true)
egl = dependency('egl', required: true)
cglm_dep = dependency('cglm')

inc = include_directories('include', 'third_party')

executable(
  'wayterra',
  'output.c',
  'pointer.c',
  'input.c',
  'game_map.c',
  'game.c',
  'renderer.c',
  'server.c',
  'wayterra.c',
  'clients.c',
  'utils/error.c',
  'utils/file_utils.c',
  'utils/gl_utils.c',
  'utils/renderer_utils.c',
  'renderers/sprite_renderer.c',
  'renderers/animated_sprite_renderer.c',
  'renderers/tilemap_renderer.c',
  'renderers/debug_renderer.c',
  'renderers/background_renderer.c',
  'game_objects.c',
  'game_world.c',
  'game_input.c',
  'game_anim.c',
  'game_physics.c',
  dependencies: [
    wlroots,
    wayland_server,
    xkbcommon,
    libdrm,
    glesv2,
    egl,
    cglm_dep
  ],
  include_directories: inc,
)
