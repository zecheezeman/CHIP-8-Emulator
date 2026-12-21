# CHIP-8 Emulator

## Setup
To run this project you must first install:
- meson
- C compiler with support for C23 (I use GCC 16.2.1)

Now run:

1. **meson setup \<builddir\>** -- where builddir is the name of the folder in which meson will build everything, preferrably use "build"
2. **meson wrap install sdl3** -- meson uses WrapDB to install and manage dependencies
3. **meson compile -C \<builddir\>** -- will download SDL3 and attempt to compile

### Setup Caveats

When instaling **SDL3** using meson, there will most likely be many different dependencies missing on your system. Do not worry, meson is very capable of telling you what is missing, and you just install it.
