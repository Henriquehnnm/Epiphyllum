# DEV_DEPENDENCIES.md — Dependências de desenvolvimento no Pop!_OS

Registro das dependências necessárias para continuar desenvolvendo o
**Epiphyllum** (C++) e o **Epiphyllum Neo** (Rust) após a migração do Fedora 45
para o **Pop!_OS** (base Ubuntu 24.04 LTS, `apt`).

Escrito em 2026-12-17, durante a pausa para troca de sistema. Fica no
repositório Legacy porque vale para a máquina inteira; o Neo referencia este
arquivo pelo fluxo Legacy → Web → desenvolvedor.

## 0. Resumo de um comando

```bash
sudo apt update && sudo apt install -y \
  build-essential cmake ninja-build pkg-config ccache git \
  qt6-base-dev qt6-multimedia-dev qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
  libboost-container-dev libboost-iostreams-dev libboost-locale-dev libboost-serialization-dev \
  libasound2-dev libvulkan-dev vulkan-validationlayers vulkan-tools \
  libgl1-mesa-dev libglx-dev libegl1-mesa-dev \
  clang-format clang-tidy gdb python3 \
  linux-tools-generic intel-gpu-tools \
  libnotify-bin xdotool wmctrl zstd libzstd-dev
```

O que **não** pode sair só do `apt` está nas seções 3 (Qt novo), 5 (FFmpeg),
8 (Android) e 9 (Rust/Neo).

## 1. Base de build

| Dependência | Versão/alvo | Pacote |
|---|---|---|
| CMake | ≥ 3.25 (apt: 3.28) | `cmake` |
| Ninja ou Make | gerador padrão | `ninja-build` |
| Compilador C++20 | GCC 13 | `build-essential` |
| pkg-config | — | `pkg-config` |
| ccache | opcional, `ENABLE_CCACHE` | `ccache` |
| Git com submódulos | `--recursive` no clone | `git` |
| zstd | usado pelo build/empacotamento | `zstd`, `libzstd-dev` |

Se o CMake do apt reclamar de política nova, instale uma versão maior pelo
repositório da Kitware ou por `pip install cmake`.

## 2. Qt 6 (frontend desktop)

O build precisa de **Widgets, Multimedia, Concurrent**, de **DBus** no Linux e
de **LinguistTools** quando as traduções estão ativas (`ENABLE_QT_TRANSLATION`
usa os `.ts` de `dist/languages/`).

```bash
sudo apt install -y qt6-base-dev qt6-multimedia-dev qt6-tools-dev \
  qt6-tools-dev-tools qt6-l10n-tools
```

**Armadilha de versão:** o apt do Ubuntu 24.04 entrega Qt **6.4**, e a base foi
desenvolvida com Qt **6.11**. Se o configure ou a compilação falharem por API
nova do Qt, instale um Qt recente pelo instalador oficial
(<https://www.qt.io/download-qt-open-source>) e aponte para ele:

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=~/Qt/6.11.2/gcc_64
```

## 3. Bibliotecas de runtime do desktop

A maioria das bibliotecas de terceiros é vendorizada em `externals/` (boost,
cryptopp, fmt, catch2, sdl2, cubeb, openal-soft, libusb, soundtouch,
vulkan-headers, fidelityfx-fsr1...). O sistema ainda precisa de:

| Pacote | Para que |
|---|---|
| `libasound2-dev` | Cubeb e OpenAL-Soft (áudio) |
| `libvulkan-dev` | loader Vulkan do backend Vulkan |
| `vulkan-validationlayers`, `vulkan-tools` | validação Vulkan (`vulkaninfo`, layers) |
| `mesa-vulkan-drivers` | driver Vulkan da Intel Iris Xe (ANV) |
| `libgl1-mesa-dev`, `libglx-dev`, `libegl1-mesa-dev` | contexto OpenGL/GLES |
| `glslang-tools`, `spirv-tools` | compilação/validação de shaders host |
| `libnotify-bin` | `notify-send` usado pelos scripts de captura |
| `xdotool`, `wmctrl` | automação de janela nas capturas (limitação no Wayland, ver 7) |

## 4. FFmpeg — a armadilha da migração

A documentação exige **FFmpeg 7.x**, e o apt do Ubuntu 24.04 entrega **6.1**.
Duas saídas:

1. build sem FFmpeg (recomendado para o Beta 2, que é 100% desempenho):

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_FFMPEG=OFF
```

2. FFmpeg 7 por PPA ou compilando da fonte, se o video dumping for necessário.

## 5. Ferramentas de qualidade e debug

| Pacote | Uso |
|---|---|
| `clang-format` | `AGENTS.md` exige `clang-format` antes do commit |
| `clang-tidy` | análise estática auxiliar |
| `gdb` | investigar o SIGSEGV intermitente (`NCCHContainer::LoadSectionExeFS`) |
| `python3` | `tools/perf_report.py` e os scripts de profiling |
| `linux-tools-<kernel>` | o `perf` do profiling do Beta 2 |

Sobre o `perf`: no Fedora ele estava travado em `perf_event_paranoid=2`. No
Pop vale o mesmo diagnóstico e a mesma solução:

```bash
sudo sysctl kernel.perf_event_paranoid=1   # ou -1
```

Para o kernel do Pop, o pacote pode não ser o `linux-tools-generic`; confirme
com:

```bash
uname -r && sudo apt install "linux-tools-$(uname -r)"
```

Sobre core dumps: no Fedora o `systemd-coredump` estava com `Storage=none`
(sem backtrace). No Ubuntu/Pop o padrão costuma gravar; confirme com
`coredumpctl` após um crash.

## 6. Regra da máquina (7,4 GiB de RAM)

Nada de build pesado em paralelo. Os limites registrados em `AGENTS.md` continuam:

```bash
CMAKE_BUILD_PARALLEL_LEVEL=1 nice -n 15 cmake --build build
CARGO_BUILD_JOBS=2 nice -n 15 cargo build    # Neo
```

## 7. Armadilhas conhecidas na migração

1. **Caminho com `C++`.** O `externals/openal-soft/CMakeLists.txt` usa `MATCHES`
   com `CMAKE_BINARY_DIR`, e o `C++` no caminho quebra a regex do CMake
   ("RegularExpression::compile(): Error in compile"), quebrando o build Android
   release local. Para buildar Android, clone fora de um caminho com `C++`, por
   exemplo `~/Projetos/Epiphyllum`. Isso muda os caminhos dos scripts de captura
   e do `STATE.md` — registrar a mudança ao fazer.
2. **`/tmp` é limpo entre sessões.** Os scripts de profiling e o perfil isolado
   (`/tmp/opencode/...`) foram perdidos na última pausa. Após a migração, guarde
   o ferramental em local durável, por exemplo `~/Projetos/perf-tools/`.
3. **Wayland.** O `xdotool` não enxerga a janela nativa sob KDE Wayland; o
   fechamento do emulador (para salvar CSV e movie) continua sendo manual.
4. **Revisão do binário.** O `CTMHeader` guarda o hash da revisão; um build novo
   em outro caminho ou sistema muda os avisos de validação de movie, sem impedir
   o playback.
5. **Dados do usuário.** ROMs, saves, shaders e configuração real ficam em
   `~/.config/epiphyllum-emu` e `~/.local/share/epiphyllum-emu`; preserve-os na
   migração.

## 8. Android (fora do Beta 2, para quando voltar)

O Android saiu do Beta 2; o build local só será necessário de novo em fase
futura. Quando for instalar:

| Dependência | Observação |
|---|---|
| `openjdk-17-jdk` | `JAVA_HOME=$HOME/.local/opt/jdk17` no ambiente antigo; no Pop, o apt já resolve |
| Android `cmdline-tools` | para `sdkmanager`; `ANDROID_HOME=~/Android/Sdk` |
| Android NDK | versão alinhada com o `CMakeLists` de `src/android` |
| `platform-tools`, `build-tools` | `adb`, `apksigner` |
| `ccache` | build fracionado |
| Gradle | wrapper do projeto; no máximo 2 workers |

## 9. Epiphyllum Neo (Rust)

| Dependência | Pacote/instalação |
|---|---|
| `rustup` + toolchain fixada | `curl --proto '=https' -sSf https://sh.rustup.rs \| sh` — o `rust-toolchain.toml` (1.100.1) instala a versão sozinho |
| CMake, pkg-config | alguns crates compilam código C |
| `libasound2-dev` | `cpal` (áudio) |
| `libvulkan-dev` | `ash` (backend Vulkan) |
| `libx11-dev`, `libxcb1` + `libxkbcommon-dev`, `libwayland-dev`, `libxcursor-dev`, `libxrandr-dev`, `libxi-dev` | `winit`/`glutin` no desktop |

## 10. Verificação pós-instalação

```bash
cmake --version          # >= 3.25
qmake6 --version         # Qt 6 (ou o Qt do instalador oficial)
pkg-config --modversion vulkan
vulkaninfo --summary     # driver ANV + layers visíveis
perf --version           # e: cat /proc/sys/kernel/perf_event_paranoid
coredumpctl              # funciona após um crash
rustc --version          # 1.100.1 (via rustup, toolchain fixada)
cargo --version
```

Build de fumaça do Legacy:

```bash
git clone --recursive https://github.com/Henriquehnnm/Epiphyllum.git
cd Epiphyllum
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_FFMPEG=OFF
CMAKE_BUILD_PARALLEL_LEVEL=1 nice -n 15 cmake --build build
./build/bin/Release/tests   # suíte completa (96 passed / 5 skipped)
```

Build de fumaça do Neo:

```bash
cd ~/Projetos/Rust/Epiphyllum_Neo
CARGO_BUILD_JOBS=2 nice cargo test --workspace
```
