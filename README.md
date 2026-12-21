<p align="center">
  <img src="data/icons/sacred-native-256.png" width="160" alt="Sacred Native logo">
</p>

<h1 align="center">Sacred Native</h1>

<p align="center">
  A native port of <b>Sacred Gold</b> for macOS on Apple Silicon and Linux (ARM64 and x86_64).<br>
  Your own copy of the game, without Windows, Wine or an emulator, at any screen size and frame rate.
</p>

<p align="center">
  <a href="https://github.com/Drashi/sacred-native/releases/latest">Upstream releases</a> ·
  <a href="#download-and-play">Getting started</a> ·
  <a href="#language-settings">Languages</a> ·
  <a href="#graphics-and-caching">Graphics and caching</a> ·
  <a href="#hd-and-widescreen">HD and widescreen</a> ·
  <a href="CONTRIBUTING.md">Building from source</a> ·
  <a href="docs/ARCHITECTURE.md">How it works</a>
</p>

<p align="center">
  <img src="docs/images/launcher.png" width="720" alt="The launcher: the game folder, its check and the chosen settings, with Play">
</p>

This is an unofficial fan project. It is not affiliated with, endorsed by or connected to the owners of the Sacred
trademark or the game's original developers and publishers. "Sacred" is their trademark.

## What this fork adds

This fork of [Drashi/sacred-native](https://github.com/Drashi/sacred-native) adds two groups of desktop launcher settings.

- **[Language](#language-settings)** lets you mix English and Russian text and audio without replacing game files.
- **[Graphics](#graphics-and-caching)** lets you batch OpenGL draws, adjust the texture memory budget and
  reuse upscaled textures across sessions.

To use these controls, [build the desktop bundle from this fork](#building-from-source) and start its launcher.
The upstream releases linked above are built from the original project.

## Highlights

- **Native on your system:** a Mac app with its own icon and a Linux bundle with a desktop entry, both started from
  a launcher that finds and checks your installation.
- **Any resolution and wide screens**, sharper 3D rendering, upscaled textures and up to 240 FPS, with game speed
  unchanged.
- **Optional extras**, all off or switchable: the original Sacred look, automatic loot pick-up, game controller
  support.
- **No game files in the download:** the game is translated from your own installation on your machine.

## You need your own copy of the game

Sacred Native contains **no game code and no game data**. It needs an installed **Sacred Gold 2.28** (English, the
DRM-free GOG release; the Steam release has DRM): the folder that holds `Sacred.exe`, `granny.dll` and `tincat2.dll`.
On macOS or Linux you can copy that folder from a Windows installation. The installation is only read, never changed.

The Steam release is the same version, but its `Sacred.exe` is protected by Steam's DRM, which keeps the game code
encrypted, so Sacred Native cannot translate it.

On the first start the launcher translates the game's own `Sacred.exe`, `granny.dll` and `tincat2.dll` into native code
on your machine (a few minutes, once per update). What ships is the runtime that replaces Windows, DirectDraw/Direct3D,
the Miles sound system and DirectShow, and a translation recipe that lists where the game's instructions are, without
any byte of the game.

## Download and play

Use the bundle built from this fork for the options above. For the original port, see the
[upstream releases](https://github.com/Drashi/sacred-native/releases).

### macOS (Apple Silicon, macOS 15 or newer)

1. Unpack `sacred-native-macos-arm64.zip` and drag **Sacred Native.app** to Applications.
2. Remove the download quarantine once (the app is signed ad hoc, not notarized):

   ```sh
   xattr -dr com.apple.quarantine "/Applications/Sacred Native.app"
   ```

3. Open **Sacred Native**. The compiler comes from Xcode's command line tools when they are installed, otherwise from
   the bundled Zig.

### Linux (ARM64 and x86_64)

1. Unpack the bundle for your machine (`sacred-native-linux-arm64.tar.gz` or `sacred-native-linux-x86_64.tar.gz`)
   anywhere and start `./sacred-launcher` in its folder. The x86_64 bundle needs glibc 2.35 or newer (Ubuntu 22.04,
   Debian 12, Fedora 36, Linux Mint 21 and later), the ARM64 one is built on Ubuntu 24.04; both use the system's
   OpenGL, X11 or Wayland and PulseAudio or ALSA.
2. Optional: `./install-desktop-entry.sh` adds Sacred Native with its icon to your desktop's application menu, for
   your user only. `--uninstall` removes it again; run it again after moving the folder.

### Linux handhelds (PortMaster, experimental)

`sacred-native-portmaster-aarch64.zip` is a PortMaster port for ARM64 handhelds with OpenGL ES 3.0 (first target:
TrimUI Smart Pro on Knulli). The handheld cannot translate the game itself: a desktop bundle of the same version
builds the game module for it with `sacred-gold --export-handheld DIR`. Installation and controls:
[tools/dist/portmaster/README.md](tools/dist/portmaster/README.md).

### The launcher

The **Game** page finds your installation (or lets you pick its folder with **Browse**), checks that it is Sacred
Gold 2.28 and sums up your settings. **Play** starts the game. The first Play translates and builds the game module
with a progress bar; later starts are immediate. The **Settings** page holds the port's options, each with a line on
what it does, and writes a change into the profile's `Settings.cfg` at once.

For a direct launch, run `./sacred-gold` on Linux or
`"/Applications/Sacred Native.app/Contents/MacOS/sacred-gold"` on macOS. Use the desktop launcher
for language selection.

### Language settings

In **Settings → Language**, choose **Text language** and **Voice language** independently.
**As installed** leaves that resource alone. **English** and **Russian** use the corresponding GOG
Sacred Gold 2.28 files. The game executable must still be the supported English edition.

Use **Language folder → Browse** to select a folder containing `en` and/or `ru`. The default is
`Languages` inside the profile. Supply only the files you need from your own copies of the game.

| Choice | File relative to the language folder | Installation fallback |
| --- | --- | --- |
| English text | `en/global.res` | `scripts/us/global.res` |
| Russian text | `ru/global.res` | `scripts/ru/global.res` |
| English audio | `en/sound.pak` | English `PAK/sound.pak` |
| Russian audio | `ru/sound.pak` | Russian `PAK/sound.pak` |

**Example — English GOG installation with Russian voices**

1. Place your Russian `sound.pak` in `SacredLanguages/ru/sound.pak`.
2. In **Language folder → Browse**, select the parent folder `SacredLanguages`.
3. Leave **Text language** at **As installed**, set **Voice language** to **Russian** and press **Play**.

For Russian text too, add `ru/global.res` and set **Text language** to **Russian**. To keep English voices
on an English installation, leave **Voice language** at **As installed**.

The launcher remembers the folder in `launcher.cfg` and the selections in `Settings.cfg` as
`TEXT_LANGUAGE` and `VOICE_LANGUAGE`. Use **Play** to apply them. The engine redirects reads without overwriting the
installation. Each explicit text choice gets its own locally built module (`game-module-en` or
`game-module-ru` next to the profile). The first launch for each can take several minutes. Changing
only the audio reuses the same module. The Russian build checks the supported Russian text resource
and adds Windows-1251 conversions for the game's string routines. The launcher does not load executable
code from the language folder. Keep the resources and generated modules local.

### Graphics and caching

Open **Settings → Graphics**. Each control works independently. The defaults below apply to a new profile.

| Control | Choices | Default | What it does |
| --- | --- | --- | --- |
| **Texture cache in memory** | 128, 512 or 1024 MiB | 128 MiB | Keeps decoded and upscaled textures in RAM so revisiting an area can reuse them. |
| **HD texture disk cache** | Off / On | Off | Stores up to 2 GiB of upscaled textures per profile for later sessions. |
| **Draw batching** | Off / On | Off | Groups adjacent compatible OpenGL draws into fewer submissions while preserving draw order. |

**For HD textures**, try **Render scale → 2x** and **HD textures → 2x upscale**. Enable the disk cache
and revisit the same area after restarting the game. The first visit generates textures. Later visits
can reuse the saved pixels. Increasing the RAM budget lets more textures stay in memory during play.

**To clear the disk cache**, quit the game and remove only `texture-cache/rgba-v1` inside the
[profile folder](#where-things-live). Switching the option off leaves the files in place. The separate
`texture-upscale.index` lists eligible textures and contains no image data.

**To compare batching**, use the same save, camera position and frame rate limit with the option on and off.
Fewer OpenGL calls may help when the CPU is busy submitting draws. FPS can stay the same when the GPU
or the frame rate limit is the bottleneck.

The launcher saves `TEXTURE_CACHE_MB`, `TEXTURE_DISK_CACHE` and `MULTI_DRAW` in `Settings.cfg`.
For a direct runtime launch, use the corresponding environment variables below. This Linux example runs from
the unpacked bundle directory. Give each profile its own disk cache directory.

```sh
SACRED_TEXTURE_CACHE_MB=1024 SACRED_UPSCALE_CACHE_DIR="$HOME/.cache/sacred-native/textures" \
  SACRED_MULTI_DRAW=1 ./sacred-gold "/path/to/Sacred Gold"
```

### Where things live

|                          | macOS                                                 | Linux                                    |
| ------------------------ | ----------------------------------------------------- | ---------------------------------------- |
| Settings, saves and log  | `~/Library/Application Support/Sacred Native/Sacred Gold` | `~/.local/share/Sacred Native/Sacred Gold` |
| Translated game module   | `~/Library/Application Support/Sacred Native/game-module` | `~/.local/share/Sacred Native/game-module` |

The log is `sacred-native.log` in the profile folder. A custom `SACRED_PROFILE` changes the profile location.

## HD and widescreen

A new profile starts fullscreen at the display's size and refresh rate with sharper rendering and textures already on.

- **Any resolution.** The game runs at the window's or display's size instead of 1024x768, including wide screens.
  Menus and loading screens designed for 4:3 are scaled to the screen height; the main menu and character select extend
  their sky and water to the full width, and the bundle's menu pictures fill the sides of the other screens.
- **Render scale** (1-4x) draws the 3D scene at a multiple of the window size and filters it down.
- **HD textures** (2-4x) upscales the game's own textures in the background; texture packs can replace them.
- **Frame rate limit** up to 240 FPS, or the display's refresh rate. Movement and game logic keep their speed.
- **Original Sacred look**: the classic UI skin, menu art and menu music that Sacred Gold ships but does not use.

Alt+Enter (Option+Enter on macOS) switches between window and fullscreen while you play.

## Gameplay extras

- **Swap weapon and skill hotkeys** under **Settings → Gameplay** (off by default, `SWAP_SLOT_KEYS : 1`).
  Use the keyboard number row to select combat arts with **1–5** and weapons with **6, 7, 8, 9, 0**
  in slot order. Chat, the console, menus, the numeric keypad and controller bindings stay unchanged.

- **Auto pick-up** (off by default): the hero picks up the loot it walks past, filtered by the game's own pick-up
  setting from the in-game Options.
- **Kept region kill counters** (off by default): the regions' enemy counters (Tab) are saved with the save game
  instead of starting over whenever the game starts or goes back to the main menu.
- **Controller** (off by default) plays the game with a gamepad: the left stick walks, A attacks the nearest enemy in
  the stick's direction, the other buttons are combat arts, potions and windows; in menus, message boxes and NPC
  dialogs the D-pad jumps between the entries, and the inventory's tabs and windows have buttons of their own.

See the bundled `README.md` for the settings keys and command-line options.

## Building from source

For the desktop launcher with language and graphics settings, follow the prerequisites in
[CONTRIBUTING.md](CONTRIBUTING.md), then run `tools/dist/make_bundle.sh` from the repository root.
On macOS open `dist/Sacred Native.app`. On Linux unpack the archive in `dist/` and run `./sacred-launcher`.

To start the game directly during development, run these commands with the game installed.

```sh
export SACRED_ASSETS="/path/to/Sacred Gold"
tools/build_macos_deps.sh                         # macOS only: SDL2, FreeType, pkg-config in build/
tools/bootstrap.sh                                # Python venv, LGPL FFmpeg, generated C
cmake -S . -B build/game -DSACRED_BUILD_GAME=ON && cmake --build build/game -j
build/game/sacred-native --assets "$SACRED_ASSETS"
```

`tools/dist/make_bundle.sh` builds the same bundle the releases carry: on macOS `dist/Sacred Native.app` and
`dist/sacred-native-macos-arm64.zip`, on Linux `dist/sacred-native-linux-<arm64|x86_64>.tar.gz` for the machine's
architecture (or the x86_64 one cross-built on ARM64, see CONTRIBUTING.md).

## How it works

[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) describes the translator, the runtime and the CPU semantics. In short:
every x86 instruction of the game becomes a few lines of C over an explicit CPU state, compiled by your C compiler.
The x87 FPU keeps its 80-bit registers; the Windows, DirectDraw, Miles and COM APIs the game imports are implemented
natively on SDL2, OpenGL, FFmpeg and FreeType.

## License

Copyright (C) 2026 Sacred Native contributors.

Sacred Native is free software: you can redistribute it and/or modify it under the terms of the GNU General Public
License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later
version (`GPL-3.0-or-later`, full text in [LICENSE](LICENSE)). It is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY. Third-party components keep their own licenses; they and the LGPL relinking notes are listed
in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). The [logo](data/icons/README.md) is the project's own and
contains nothing of the game.
