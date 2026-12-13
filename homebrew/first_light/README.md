# Epiphyllum: First Light

**First Light** is a small, original homebrew demo made for the Epiphyllum
Emulator project. It exists so the project can publish screenshots and short
gameplay material without using games, art, music, characters or brands owned by
Nintendo or any other third party.

The demo is intentionally short and simple: a glowing light collects five seeds,
each one awakens a petal, and a final bloom closes the loop.

## Content policy

All code and procedural art in this directory are original to this project.
There are no downloaded textures, fonts, audio files, models, ROMs, firmware,
keys or third-party assets. The only image used by the build is the project
logo supplied by the developer for Epiphyllum Emulator.

The SMDH icon is generated from that logo at build time.

## Controls

- **A**: start the demo, or play again after the bloom scene.
- **D-pad / Circle Pad**: move the light.
- **Select**: enter the three frozen photo framings; press again to cycle them.
- **Start**: pause or resume outside the photo framings.

The framings are deterministic: they rebuild the same state every time, so the
capture procedure does not depend on wall-clock timing.

## Structure

- `src/` — demo code, shared between the 3DS build and the host preview
- `tools/` — 3DS packaging, icon generation and host preview front-end
- `build-host/` — generated host preview and reference frames, not committed
- `build-3ds/` — generated 3DS artifacts, not committed

## Host preview

The host preview is a development tool for observing the same rendering and game
logic without a 3DS or a cross toolchain:

```bash
make host-preview
./build-host/host-preview
```

It writes PPM frames to `build-host/frames/`.

The curated screenshot framings used by the capture pipeline can also be
rendered on the host:

```bash
make photo-preview
```

That writes the three frozen framings to `build-host/photos/`.

## 3DS build

The 3DS build uses devkitPro and libctru, normally inside a Podman container:

```bash
tools/build_3dsx.sh
```

The resulting `first_light.3dsx` can be opened directly by Epiphyllum Emulator:

```bash
epiphyllum build-3ds/first_light.3dsx
```

## Source layout

| Path | Responsibility |
|---|---|
| `src/game.c` | state machine, gameplay and deterministic simulation |
| `src/render.c` | procedural 2D renderer shared by both platforms |
| `src/font.h` | tiny original 3x5 font used for on-screen text |
| `src/platform.h` | platform-independent framebuffer types |
| `src/platform_3ds.c` | libctru input/output |
| `src/platform_host.c` | headless framebuffer used by the preview |
| `tools/host_preview.c` | writes deterministic PPM reference frames |
| `tools/build_3dsx.sh` | container-aware `.3dsx` build |

## License

The original source code in this directory is distributed under the GNU General
Public License v3 or any later version, as described in the root `LICENSE.txt`.
The `libctru` library and the devkitPro toolchain keep their own licenses and
notices; they are build-time dependencies and are not vendored here.