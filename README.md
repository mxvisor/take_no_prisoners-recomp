# Take No Prisoners — a native port by static recompilation

A native port of the Windows game *Take No Prisoners* to Linux, Windows and Android. The
original `tnp.exe` is statically recompiled with [SR](https://github.com/M-HT/SR): every
instruction of the game becomes native code, and the game runs its own logic as it did in
Windows. What Windows and DirectX gave it comes from the port's runtime,
[SR-SDK](https://github.com/mxvisor/SR-SDK), on SDL2 and OpenGL.

The port is a work in progress: the game starts and plays, with known bugs.

No game data is included. The build and the game need your own copy of the game's CD.

![The start of the first level, in the 3D mode](docs/level.jpg)

## The original

| | |
|---|---|
| Game | *Take No Prisoners*, a top-down action game in a post-apocalyptic city |
| Developer | Raven Software |
| Publisher | Red Orb Entertainment (Broderbund) |
| Year | 1997 |
| Platform | Windows 95, DirectX, CD-ROM |
| Executable | `tnp.exe`, a PE32 GUI program: Microsoft Visual C++ |
| Graphics | DirectDraw, software modes (ModeX, Filtered, Emulated, Windowed); a "3D Mode" on Direct3D (`IDirect3D`, version 1) |
| Sound | DirectSound |
| Music | the CD's audio tracks, or MIDI (winmm's MIDI stream) |
| Movies | AVI (Video for Windows: `AVIFIL32`, `MSVFW32`) |
| Input | DirectInput: keyboard, mouse |
| Network | DirectPlay, WinSock |

## How the port works

- **Recompilation.** SR's Win32 recompiler (SRW) translates `tnp.exe` into llasm, an
  intermediate language. SR-SDK lowers it to LLVM IR, and LLVM compiles it for x86-64 and
  arm64.
- **Win32 runtime** (SR-SDK `runtime/win32`): the windows and messages, the files, the
  registry, the CD drive and its volume, DirectDraw, DirectSound, DirectInput, the AVI
  movies (the AVI file and video decompressor interfaces), and the MIDI stream, played by
  a software synthesizer (TinySoundFont) with a General MIDI bank, `soundfont.sf2` of the
  game directory: the build cuts FluidR3_GM, installed on its system, to the presets of the
  game's music (`soundfont=` of `game/distrib.cfg`).
- **Direct3D** (SR-SDK `WinApi-d3d.c`, `d3d_gl=yes`): the game's 3D modes, offered in its
  "Choose Mode" list, are drawn with OpenGL (OpenGL ES 3 on Android).

## What works

- The game starts, shows its movies and menus, and plays in its software and its 3D
  modes, with sound and its music, from the CD or MIDI.
- Linux (x86-64, arm64), Windows (x86-64; it also runs under Wine); Android (arm64) builds,
  with on-screen buttons: walking under the left thumb, the fight under the right one. The
  on-screen buttons of Android are a prototype: their layout is not final yet.
- The port's panel (F12): the size of the picture, the window or the full screen, the
  frame rate, the gamepad, and the port's settings, saved at once in
  `take-no-prisoners.cfg`.

![The port's panel (F12) over a fight of the game's demo, in Direct3D at 1024x768](docs/panel.jpg)

![The first level on an Android phone, with the port's on-screen buttons (a prototype)](docs/android.jpg)

## Mods

By default the port looks and plays as the original. A mod is a key of
`take-no-prisoners.cfg`, off by default:

| Key | What it does |
|---|---|
| `Display_Additional_Resolutions` | "Choose Mode" (Options, Video Options, Video Modes) lists 1024×768 … 1600×1200 too, in 8 bits (the game's own renderer) and 16 bits (Direct3D) (`on`); also the panel's item "More resolutions", from the next start |
| `Display_Antialiasing` | the edges of the 3D smoothed in the 3D modes (multisampling: `on`, 2, 4, 8); also the panel's item "Antialiasing" |
| `Display_Shader` | a filter of the whole picture: `smooth`, `pixelart`, `scanlines`, `crt`; also the panel's item "Filter" |
| `Display_Widescreen` | "Choose Mode" lists the 16:9 and 16:10 modes too, 854×480 … 1920×1200, in 8 and 16 bits (`on`; also the panel's item "Widescreen (next start)"): the view is wider with square pixels, the HUD at the edges, the movies in their own proportions |

!["Choose Mode" with Display_Additional_Resolutions: the game's own modes and the d3d ones up to 1600x1200](docs/modes.jpg)

![The same place in 4:3, 16:10 and 16:9 with Display_Widescreen](docs/widescreen.gif)

*Display_Widescreen: the 3D mode in 1280×960, 1280×800 and 1280×720.*

## Not done yet

- Known bugs of the port, to be fixed one by one.
- Network play: DirectPlay answers "unsupported".

## Building

Requirements: Python 3, SCons, GCC or Clang, LLVM's `opt` and `llc`, SDL2 and SDL2_mixer;
FluidR3_GM, the package `fluid-soundfont-gm` (`soundfont-fluid` on Arch), for the music; MinGW-w64 for Windows; the Android SDK and NDK for Android (see
[SR-SDK's README](https://github.com/mxvisor/SR-SDK#requirements)).

The recompiler reads `tnp.exe` from the CD (it is packed in the installer's `tnp.z`, which
the build unpacks), so the image is needed for the build as well. Put it where `image=` of
[`game/distrib.cfg`](game/distrib.cfg) points, beside the repository: `../iso/TNP.mds`
(an Alcohol 120% image, with its `.mdf`). The build checks the executable against the
SHA-256 in `game/recomp/`.

```sh
git clone --recursive https://github.com/mxvisor/take_no_prisoners-recomp.git
cd take_no_prisoners-recomp
make linux      # build/bin/x64-linux/take-no-prisoners-x64
make windows    # MinGW-w64 cross build, with the SDL DLLs
make apk        # Android, arm64
make distrib    # the archive with the game directory, in build/distrib/ (your own copy: it holds the game's files)
make release    # the program alone, without the game's files, for your own installed game: build/distrib/take-no-prisoners-x64-port.zip
```

## Running

```sh
./run-sdl.sh            # the Linux build
./run-sdl-wine.sh       # the Windows build under Wine
./run-orig-wine.sh      # the original tnp.exe under Wine, for comparison
```

The launchers run the game on `build/distrib/data`: the game directory as the game's
installer makes it, with the movies and the CD's audio tracks as files. `make
distrib-data` makes it from the image. The port writes into `build/run`.

## License

The code of this repository is under the MIT license: see [`LICENSE`](LICENSE). SR-SDK
and SR are under the MIT license as well: see `SR-SDK/LICENSE` and `SR-SDK/NOTICE.md`.
SR is by Roman Pauer; this port stands on it. The sound bank of the MIDI music, which the
build makes, is FluidR3_GM by Frank Wen, under the MIT license (`soundfont.LICENSE`
beside it).

*Take No Prisoners* itself, its executable and its data belong to their owners and are not
part of this repository.
