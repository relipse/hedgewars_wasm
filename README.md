# hedgewars_wasm

[Hedgewars](https://www.hedgewars.org) 1.1.0-dev in the browser, as WebAssembly, for phones, tablets and computers. Play with fingers, a controller,
or mouse and keyboard, against the computer or friends at the same screen. It needs no threads and no special server headers.

Made for [Kinsman Platform](https://kinsman.cc). This is a changed version, not an official release, and comes without any warranty. Hedgewars is by Andrey Korotaev and many others: see `CREDITS.txt`.

## State

Rounds were played to the end in headless Chromium on a Mac, by touch and with a simulated controller. **Not tried yet: Safari, iPhone, real phones.**
Missing: online play, missions, training, saved teams, the sentry weapon.

## Build

Needs Emscripten 6.0.2, CMake, Ninja, Python 3, and Rust with the target `wasm32-unknown-emscripten`.

    bash build.sh                  # makes site/
    node serve.mjs site 8001       # then open http://127.0.0.1:8001/

## What is where

| Folder | What | From |
|---|---|---|
| `webwars/` | the engine: Pascal source (`hedgewars/hedgewars/`), the C made from it (`generated/pas2c/`), the map generator in Rust, Lua, the converter pas2c (`hedgewars/tools/pas2c/`) | [apmlabs/webwars](https://github.com/apmlabs/webwars) 406e53f, based on [hedgewars/hw](https://github.com/hedgewars/hw) 1bbc396d3 |
| `dave/` | another browser version, of 1.0.3. Used here: `web/data.py`. `port/` and `page/` started from its files | [DaveLearn/hedgewars-web](https://github.com/DaveLearn/hedgewars-web) 06617b6 |
| `port/` | what stands around the engine: `gl1.c` (old OpenGL calls on WebGL 2) and `step.c` (one picture per call, buttons, fingers) are new; `web.c` and `hooks.h` are changed | here |
| `page/` | the page: `index.html` and `page.js` are new, `engine.js` is changed | here |
| `gamedata/share/` | pictures, sounds, music, maps | [TheChosenOne1984/HedgewarsWeb](https://github.com/TheChosenOne1984/HedgewarsWeb) 651be0f |
| `gamedata/QTfrontend/` | the desktop menu's source; the ready-made rules and weapon sets are read from it | Hedgewars 1.0.3 |

Also changed: `webwars/hedgewars/project_files/hwc/rtl/Math.h`. Every changed file says so in its first line.

## The Pascal and the C

`build.sh` compiles the C files in `webwars/generated/pas2c/`, as WebWars published them. They were converted from the Pascal by pas2c, a Haskell program
that is included. They were not converted again here, and WebWars' settings may have differed a little from the Pascal source in this repository.

## Licence

GNU General Public License, version 2: see `COPYING`. The new files here are under the same licence. Music: `MUSIC.txt`. Fonts: `FONTS.txt`.
