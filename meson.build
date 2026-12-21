project(
  'chip8_emulator',
  'c',
  default_options: ['c_std=c23', 'default_library=static'],
  )

sdl3_dep = dependency('sdl3')

executable(
'chip8_emu',
'main.c',
c_args:['-Wall', '-Werror', '-Wpedantic', '-Wswitch'],
dependencies: sdl3_dep)
