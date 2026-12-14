<div align="center">

<img src="dist/epiphyllum.png" width="180" alt="Epiphyllum Emulator" />

**A free and open-source high-level emulator for the Nintendo 3DS.**

Desktop, Android and libretro.

</div>

---

## What is this

Epiphyllum Emulator is a free, open-source, high-level emulator (HLE) for the
Nintendo 3DS. It emulates the system at the level of the operating system and
its APIs, so games run without a copy of the original firmware and can benefit
from the host machine: higher internal resolutions, modern controllers and
configurable scaling.

It is written in C++20 and is built for desktop, Android and libretro frontends
from the same source tree.

## Highlights

- **Three renderers**: OpenGL, Vulkan (experimental) and a CPU reference
  renderer.
- **Window adaptation filters**: Nearest, Bilinear, Bicubic, Lanczos and
  AMD FidelityFX Super Resolution 1 (EASU + RCAS), applied per 3DS screen while
  the layout is composed.
- **Texture filters** for guest textures: None, Anime4K, Bicubic, ScaleForce,
  xBRZ and MMPX.
- **Internal resolution** from native (400×240) up to 18×, with an option to
  force integer scaling.
- **Adjustable FSR sharpness**, ambient blur background, post-processing
  shaders, stereoscopic 3D and anaglyph modes.
- **Screenshots and video dumping** capture exactly the filtered composition
  you see: the display filter is never applied a second time.
- **Per-game configuration** with deterministic fallbacks, so an invalid or
  missing value always resolves to a known behavior.
- **Save states and game recording**, custom texture loading and dumping, and a
  configurable disk shader cache.
- **Multiplayer rooms** through `citra_room`, plus a `citra_cli` command-line
  frontend for headless runs and compression utilities.

## Screenshots

<div align="center">

<img src="docs/screenshots/sonic-generations-mushroom-hill.jpg" width="32%" alt="Epiphyllum running Sonic Generations in Mushroom Hill" />
<img src="docs/screenshots/sonic-generations-casino-night.jpg" width="32%" alt="Epiphyllum running Sonic Generations in Casino Night" />
<img src="docs/screenshots/sonic-lost-world-windy-hill.jpg" width="32%" alt="Epiphyllum running Sonic Lost World in Windy Hill" />

</div>

> **Demonstration material.** These screenshots are included strictly to
> demonstrate emulator output. The games, characters, logos and trademarks shown
> are copyrighted property of their respective owners and are used here only for
> illustration and compatibility reporting. They do not imply endorsement,
> licensing or affiliation. They do not distribute game data, code, audio or ROMs
> and do not encourage piracy: use Epiphyllum Emulator only with games you legally
> own and backups you created yourself.

## Supported platforms

| Platform | Architecture | Notes |
|---|---|---|
| Windows | x86-64 | Qt frontend and the room host |
| macOS | Apple Silicon and x86-64 | Universal bundles are produced by the CI |
| Linux | x86-64 and ARM64 | AppImage bundles are produced by the CI |
| Android | arm64-v8a, x86-64 | Vanilla and Google Play build variants |
| libretro | x86-64, ARM64 | Built on demand with `-DENABLE_LIBRETRO=ON` |

The Beta 1 pre-release is published as a source-only release:
[`epi-v0.1.0-beta.1`](https://github.com/Henriquehnnm/Epiphyllum/releases/tag/epi-v0.1.0-beta.1).
There are no official prebuilt binaries yet. Continuous integration builds
every branch and pull request, and the artifacts of those workflow runs can be
used for testing.

## Requirements

### Desktop

```
Operating system: Windows 10 (64-bit), macOS 13.4 (Ventura) or modern 64-bit Linux
CPU:               x86-64 or ARM64, SSE 4.2 required
                   around 1,800 PassMark single-core points
GPU:               OpenGL 4.3 or Vulkan 1.1
Memory:            2 GB minimum, 4 GB recommended
```

### Android

```
Operating system: Android 10.0+ (64-bit)
CPU:               arm64 or x86-64, Snapdragon 835-class single-core performance
GPU:               OpenGL ES 3.2 or Vulkan 1.1
Memory:            2 GB minimum, 4 GB recommended
```

## Building from source

The build requires CMake 3.25 or newer, Ninja or Make, and a C++20-capable
compiler. Most third-party libraries are vendored in `externals/` and are
fetched automatically when the repository is cloned recursively.

```bash
git clone --recursive https://github.com/Henriquehnnm/Epiphyllum.git
cd Epiphyllum
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

External dependencies that are not vendored:

- **Qt 6** (Widgets, Multimedia, Concurrent; DBus on Linux; LinguistTools when
  translations are enabled) for the desktop frontend
- **SDL 2**, **Boost** (container, locale, serialization, iostreams),
  **SoundTouch**, **libusb**, **OpenAL-Soft**
- **Vulkan headers and loader** for the Vulkan backend
- Optional: **FFmpeg**, **Cubeb**, **Discord RPC**

Platform-specific notes:

- **Windows**: use the vcpkg toolchain as shown in `.ci/win-msvc.sh`, or the
  MXE cross build in `.ci/win-mxe.sh`.
- **macOS**: `.ci/macos.sh` and `.ci/macos-universal.sh` show the working
  configuration (Conan or Homebrew dependencies).
- **Linux**: `.ci/linux.sh` builds the AppImage and runs the test suite.
- **Android**: open `src/android/` in Android Studio, or run
  `./gradlew assembleVanillaRelease` as done in `.ci/android.sh`.

The scripts under `.ci/` are the reference for the exact flags and dependency
versions that the continuous integration uses.

## Documentation

- [User guide: graphics and scaling settings](docs/user_guide.md) — texture
  filters, window adaptation filters, FSR 1 and its sharpness, ambient blur,
  post-processing, internal resolution and scaling.
- [Presentation pipeline](docs/presentation_pipeline.md) — the canonical order
  of the graphics stages, the backends and their integration points.
- [Development guide](docs/development.md) — architecture, renderer contracts,
  filtering fallbacks, build options, extension points and known limitations.
- [Beta 1 release notes](docs/release-notes/beta-1.md) — published source-only
  pre-release status, upstream base, validation and known limitations.

## Repository layout

| Path | Contents |
|---|---|
| `src/core/` | Emulation core, services, save states and recording |
| `src/common/` | Common types, settings and platform utilities |
| `src/video_core/` | Rasterizers, renderers and host shaders |
| `src/citra_qt/` | Qt desktop frontend |
| `src/android/` | Android frontend (Kotlin, JNI and Gradle) |
| `src/citra_libretro/` | libretro core adapter |
| `src/citra_room*` | Multiplayer room host and its standalone executable |
| `src/tests/` | Unit test suite (Catch2) |
| `dist/` | Packaging, icons and themes |

## Contributing

Bug reports and pull requests are welcome in the
[issue tracker](https://github.com/Henriquehnnm/Epiphyllum/issues) of this
repository. Please include the build configuration, the backend in use and, when
possible, the steps needed to reproduce the problem.

The Qt frontend is translatable; the `.ts` files under `dist/languages/` are the
source for every supported language.

## License and credits

Epiphyllum Emulator is free software, distributed under the GNU General Public
License. The full text is in [`LICENSE.txt`](LICENSE.txt) and the licenses of
the third-party components are listed in [`misc/licenses/`](misc/licenses) and in
the header of each source file; some files keep their original GPLv2-or-later
notices.

The codebase derives from the Citra and Azahar emulators, and their copyright,
license and attribution notices are preserved wherever their code remains.

The licensing and provenance of vendored code, including FidelityFX FSR 1, are
recorded in [Licenses and provenance](docs/licenses.md).

## Thanks

Epiphyllum Emulator is built on the Azahar codebase, and it would not exist
without it. Our sincere thanks to the Azahar Emulator developers and
contributors for their incredible work: a high-quality, actively maintained
Nintendo 3DS emulator, a codebase that stays healthy and readable, and a
project that remains open and welcoming to contributors.

Thank you for the code, the reviews and the care that keeps this community
running.

## Disclaimer

Epiphyllum Emulator is not affiliated with, and has not been reviewed or
endorsed by, Nintendo. All trademarks are the property of their respective
owners. Please only use the emulator with games you legally own.