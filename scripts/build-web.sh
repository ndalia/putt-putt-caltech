#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
output=${1:-build-web}
mkdir -p "$output"
cp web/index.html "$output/"
emcc -O2 -Iinclude demo/golf.c library/sdl_wrapper.c library/vector.c library/list.c \
  library/polygon.c library/star.c library/force.c library/body.c library/scene.c \
  library/forces.c library/collision.c library/golf_course.c \
  -sUSE_SDL=2 -sUSE_SDL_GFX=2 -sUSE_SDL_IMAGE=2 -sUSE_SDL_TTF=2 -sUSE_SDL_MIXER=2 \
  -sALLOW_MEMORY_GROWTH=1 --preload-file static/fonts@/static/fonts \
  --preload-file static/sound@/static/sound --preload-file static/data/.gitkeep@/static/data/.gitkeep \
  -o "$output/golf.js"
