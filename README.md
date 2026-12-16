# Putt Putt Caltech

A two-player miniature golf game built in C with SDL2 for **Caltech CS 3, Introduction to Software Design (Spring 2021)**. It uses the course team's 2D physics engine for drag-to-shoot controls, moving obstacles, coins, powerups, and three courses.

**[Play the browser demo](https://ndalia.github.io/putt-putt-caltech/)**

The browser version runs the original C game through WebAssembly. Click **Start game**, then drag and release to shoot. Scores last for the current browser session.

## Play locally

Install a C compiler, Make and the SDL2 development libraries. On macOS with Homebrew:

```sh
brew install sdl2 sdl2_gfx sdl2_image sdl2_ttf sdl2_mixer
make run
```

The yellow ball goes first. Drag from your ball and release to shoot. After the opening shot, the ball farther from the hole goes next. Press **Left Arrow** to toggle music and **Right Arrow** to change the color mode. Lower scores win. The local leaderboard is written to `static/data/leaderboard.txt`.

## Verify

```sh
make test
make bin/golf
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./bin/golf --smoke-test
```

The smoke test initializes the game and renders five frames. The game entry point is `demo/golf.c`. Physics, collision and scene code live in `library/`.

## Build the browser edition

With Emscripten 4.0.23 active, run `./scripts/build-web.sh` and serve the resulting `build-web/` directory over HTTP. GitHub Pages serves the built files from the `gh-pages` branch.

## Credits

Team coursework by Neha Dalia and the Caltech CS 3 project group. The archived commits include teammates under the handles `depeili` and `jshi`, and course contributions from Adam Blank. The SDL wrappers, course interfaces, and historical test materials have their original course provenance. The restored demo uses generated audio (`static/sound/generate.py`) and [Atkinson Hyperlegible](static/fonts/OFL.txt) under the SIL Open Font License.
