# Epiphyllum Emulator — User Guide

This guide covers the graphics settings that control how the emulated Nintendo
3DS screens are scaled and presented. It explains what each option does, the
defaults, and what happens when a filter cannot be used.

The options are available in **Configure → Graphics** and
**Configure → Enhancements**. The exact labels below match the Qt desktop
frontend. The Android frontend exposes the same settings with the same
semantics.

> Epiphyllum Emulator is not affiliated with or endorsed by Nintendo. See the
> [README](../README.md) for requirements, attribution and building from source.

## 1. Three stages that are often confused

Epiphyllum has three independent graphics stages. Changing one does not change
the others:

| Stage | What it processes | Where it is configured |
|---|---|---|
| **Texture Filter** | The game's own textures, before they are sampled by the emulated GPU. | Enhancements → Texture Filter |
| **Window Adaptation Filter** | Each 3DS screen or eye while it is scaled into the window layout. | Enhancements → Window Adaptation Filter |
| **Post-Processing Shader** | The already composed image, as a final full-screen effect. | Enhancements → Post-Processing Shader |

A texture filter cannot change the size of the 3DS screens in the window, and a
window adaptation filter cannot make the game's textures sharper. Keeping this
separation in mind avoids stacking two filters that fight each other.

## 2. Texture filtering

### 2.1 Texture Filter

**Location:** Enhancements → **Texture Filter**<br>
**Default:** None

This option upscales the textures produced by the game inside the emulated
rasterizer. It runs before the textures are sampled and is independent of the
window size.

| Value | Effect |
|---|---|
| **None** | Leaves guest textures untouched. Recommended unless a game looks soft or blocky. |
| **Anime4K** | Edge-directed upscaling tuned for anime-style art. |
| **Bicubic** | Cubic interpolation; a general-purpose smooth upscale. |
| **ScaleForce** | Edge-aware upscaling intended to preserve detail. |
| **xBRZ** | Pixel-art scaling. |
| **MMPX** | Pixel-art scaling with a different edge rule set. |

Texture filters can be expensive and can introduce artifacts in games whose art
was not meant to be scaled. Prefer **None** and use the window adaptation filter
for display scaling.

### 2.2 Texture Sampling

**Location:** Graphics → **Texture Sampling**<br>
**Default:** Application Controlled

This option overrides the sampler filter that the game asks for when its
textures are read.

| Value | Effect |
|---|---|
| **Application Controlled** | Keeps the filtering chosen by the game. Use this unless you have a reason to override it. |
| **Nearest Neighbor** | Forces blocky, unfiltered sampling. |
| **Linear** | Forces smooth, linear sampling. |

Texture Sampling is not the same as Texture Filter: it changes how an existing
texture is read, not whether the texture is upscaled.

## 3. Window adaptation

**Location:** Enhancements → **Window Adaptation Filter**<br>
**Default:** Bilinear

This filter is applied once per 3DS screen or eye while the screen is placed
into the window layout. It controls how the emulated image is scaled to the
size and position chosen by the layout, without touching the game's textures.

| Value | Effect | Cost |
|---|---|---|
| **Nearest** | No interpolation. Crisp, blocky pixels; the best choice for pixel-perfect art when the scale is an integer. | Lowest |
| **Bilinear** | Smooth linear filtering. A safe default that works in every layout. | Lowest |
| **Bicubic** | Catmull-Rom cubic resampling. Sharper than Bilinear, with mild ringing on high-contrast edges. | Low |
| **Lanczos** | Lanczos3 resampling. Sharper still, with stronger ringing possible. | Low |
| **Fsr1** | AMD FidelityFX Super Resolution 1: EASU upscaling followed by RCAS sharpening. Intended for upscaling by more than 1× and up to 4× per axis. | Moderate |

Nearest and Bilinear sample the screen directly during composition. Bicubic,
Lanczos and FSR 1 render an intermediate texture with a fragment shader pass in
both the OpenGL and Vulkan backends.

### 3.1 FSR 1 specifics and fallbacks

FSR 1 applies two fragment passes to an intermediate RGBA8 target:

1. **EASU** upscales the screen or eye to the destination size in the layout.
2. **RCAS** sharpens the EASU result at the same size.

FSR 1 is only used when the destination is a real upscale:

- The destination must be **larger than the source** on both axes.
- The destination must be **at most 4× the source** on each axis.

When the destination is 1:1, a downscale, or larger than 4×, Epiphyllum uses a
bilinear fallback pass for that screen or eye. In stereoscopic 3D the decision
is made independently for each eye.

A device or backend that cannot compile or link the adaptation shaders, or that
does not support the required floating-point path, resolves Bicubic, Lanczos
and FSR 1 to **Bilinear**. The emulator does not fail; it falls back to the
filter the backend can run.

### 3.2 FSR Sharpness

**Location:** Enhancements → **FSR Sharpness**<br>
**Default:** 25%<br>
**Range:** 0–200%

This value fine-tunes the RCAS stage when **Fsr1** is the selected window
adaptation filter. It is a sharpness-*reduction* scale, expressed in hundredths
of a stop:

- **0%** keeps the maximum sharpening that RCAS applies.
- Larger values progressively soften the image, up to **200%**.

The 25% default is a mild reduction. Lower it toward 0% if the image looks too
soft, and raise it if sharpening halos or noise become distracting. The setting
has no effect when another window adaptation filter is selected.

> Note: the comment in the legacy `default_ini.h` describes the opposite
> direction ("0 disables sharpening, 200 is maximum"). The shader path is the
> source of truth and is what this guide documents; aligning that comment is
> tracked as a known issue.

## 4. Ambient Blur

**Location:** Enhancements → **Ambient Blur**<br>
**Default:** Off

Ambient Blur fills the empty area around the 3DS screens with a blurred,
dimmed and desaturated copy of the game image, instead of a solid background.

- Only the **top screen** is used as the source; the bottom screen never
  contributes.
- The source is cropped in **Cover** mode with a small overscan, so it fills
  the window without stretching.
- The effect is drawn **behind** the screens. The window adaptation filter and
  the composition still apply to the screens on top of it.

| Option | Default | Range | Effect |
|---|---|---|---|
| **Ambient Blur** | Off | On/Off | Enables the blurred background. Disabled keeps the previous behavior. |
| **Dim** | 45% | 35–55% | Multiplies the blurred color. Lower values darken the background. |
| **Temporal** | 90% | 0–100% | Percentage of the previous frame kept in the blend. Higher values smooth transitions more. |

Each window keeps its own temporal history. Ambient Blur costs extra GPU work,
so leave it off if you prefer the lowest latency or the highest frame rate.

## 5. Post-processing

**Location:** Enhancements → **Post-Processing Shader**<br>
**Default:** None (builtin)

A post-processing shader is a final full-screen effect applied to the already
composed image, after the 3DS screens have been adapted to the window. It is a
separate stage: it does not replace the Texture Filter or the Window Adaptation
Filter.

The post-processing path is currently consumed by the OpenGL backend. Its
built-in **None** option leaves the composed image unchanged. The anaglyph
stereoscopic mode has its own shader selection (default **Dubois (builtin)**).

## 6. Rendering resolution and scaling

### 6.1 Internal Resolution

**Location:** Enhancements → **Internal Resolution**<br>
**Default:** Native (400×240)

This option increases the resolution at which the game is rendered, from
**Native (400×240)** up to **18× Native**, or **Auto (Window Size)** to match
the window. It improves the source image before any display filter runs. It is
distinct from the Window Adaptation Filter, which only scales the finished
image.

Higher values increase GPU load. If you only want a larger window image, keep
Internal Resolution at Native and choose an adaptation filter instead.

### 6.2 Use Integer Scaling

**Location:** Enhancements → **Use Integer Scaling**<br>
**Default:** Off

When enabled, the larger screen in every layout is scaled by an integer factor
of the original 240-pixel height. This avoids uneven pixel sizes and pairs well
with **Nearest**. It can leave unused space around the image.

## 7. Defaults and fallbacks

| Setting | Default | Valid values | Notes |
|---|---|---|---|
| Texture Filter | None | None, Anime4K, Bicubic, ScaleForce, xBRZ, MMPX | Guest textures only |
| Texture Sampling | Application Controlled | Application Controlled, Nearest Neighbor, Linear | Overrides the game's sampler |
| Window Adaptation Filter | Bilinear | Nearest, Bilinear, Bicubic, Lanczos, Fsr1 | Applied once per screen or eye |
| FSR Sharpness | 25% | 0–200% | RCAS sharpness-reduction scale |
| Ambient Blur | Off | On/Off | Uses the top screen only |
| Dim | 45% | 35–55% | Lower darkens more |
| Temporal | 90% | 0–100% | Previous-frame blend percentage |
| Post-Processing Shader | None (builtin) | Installed shaders | OpenGL backend currently |
| Internal Resolution | Native (400×240) | Auto, Native, 2×–18× Native | Guest render resolution |
| Use Integer Scaling | Off | On/Off | Integer multiples of 240 px height |

Fallback rules:

- An unknown or out-of-range Window Adaptation Filter resolves to **Bilinear**.
- The legacy `filter_mode` boolean is migrated when the new key is missing or
  invalid: `true` becomes **Bilinear**, `false` becomes **Nearest**.
- A filter the backend cannot run resolves to **Bilinear**.
- FSR 1 falls back to the bilinear pass when it cannot upscale (1:1, downscale,
  or beyond 4×), per screen or eye.
- FSR Sharpness is clamped to the 0–200% range.

## 8. Recommended combinations

| Goal | Suggested settings |
|---|---|
| Pixel-perfect or retro look | Internal Resolution Native, Window Adaptation **Nearest**, Use Integer Scaling on, Ambient Blur off |
| Balanced default | Window Adaptation **Bilinear**, Texture Filter None, Ambient Blur off |
| Sharper upscale | Window Adaptation **Bicubic** or **Lanczos** |
| Quality upscale with light sharpening | Window Adaptation **Fsr1**, FSR Sharpness around 25%, Texture Filter None |
| Softer, cinematic background | Ambient Blur on, Dim 45%, Temporal 90% |

Avoid combining a texture upscaler (for example xBRZ) with a sharpening window
filter at high strength; the result can look oversharpened. When in doubt,
change one setting at a time.

## 9. Per-game settings and capture

Most graphics settings are switchable per game. In the per-game configuration
dialog, leaving an option on its global value makes the game inherit the global
setting; setting an explicit value creates a per-game override. Resetting the
override returns the option to the global value.

Screenshots and video dumping capture the same filtered composition that is
shown in the window. They do not apply the window adaptation filter a second
time, so the saved image matches what you see.

## 10. Distribution identity and log files

Epiphyllum keeps the Azahar/Citra names internally for provenance and
compatibility, but the installed application uses the Epiphyllum identity:

| Item | Current value |
|---|---|
| Android package (vanilla) | `org.epiphyllum.emu` (debug builds append `.debug`) |
| Android package (Google Play flavor) | `io.github.lime3ds.android` until the release candidate |
| macOS application bundle | `Epiphyllum.app` |
| macOS bundle identifier | `org.epiphyllum.emu` |
| Log file | `epiphyllum_log.txt` |

The log is written inside the configured user directory. The Android log viewer
also lists `azahar_log.txt` and `azahar_log.old.txt`, so logs written by older
versions remain accessible. User data directories use the Epiphyllum names and
keep read-compatible fallbacks to the Azahar, Citra and Lime3DS directories.
