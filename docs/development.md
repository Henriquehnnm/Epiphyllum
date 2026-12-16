# Documentação de desenvolvimento do Epiphyllum

Este documento descreve a arquitetura, o build, os contratos internos, o
pipeline gráfico, os critérios de fallback e os pontos de extensão do
Epiphyllum Emulator. Ele é destinado a pessoas que vão compilar, manter,
depurar ou estender o projeto.

Ele complementa, e não substitui:

- [`AGENTS.md`](../AGENTS.md): governança, escopo e workflow de execução;
- [`README.md`](../README.md): visão pública, requisitos e build básico;
- [`docs/user_guide.md`](user_guide.md): documentação de usuário;
- [`docs/presentation_pipeline.md`](presentation_pipeline.md): auditoria
  detalhada do pipeline de apresentação;
- [`docs/azahar_sync.md`](azahar_sync.md): política de sincronização com o
  upstream Azahar;
- [`docs/licenses.md`](licenses.md): licenças, proveniência e revisão do
  FidelityFX FSR 1.

## 1. O que o Epiphyllum é, tecnicamente

O Epiphyllum é um emulador de alto nível, livre e de código aberto, para o
Nintendo 3DS. Ele não executa jogos por tradução dinâmica de instruções do
processador do 3DS inteiro; ele emula os serviços e as APIs do sistema.

O código deriva da linhagem Azahar/Citra. A proveniência continua preservada:
copyrights, licenças, nomes internos, diretórios de código, alvos CMake,
chaves de configuração persistidas e identificadores de compatibilidade do
guest não são renomeados por causa da identidade externa do projeto.

O Beta 1 foi fechado e a distribuição pós-Beta 1 está concluída. O próximo
bloco macro do roadmap é o Beta 2; o escopo detalhado está em
[`TODO.md`](../TODO.md).

## 2. Compilação e build

### 2.1 Requisitos

- CMake 3.25 ou superior;
- compilador C++20;
- Ninja ou Make;
- Git com submódulos baixados;
- dependências externas listadas mais abaixo;
- FFmpeg 7.x apenas quando `ENABLE_FFMPEG` estiver ativo.

Clone o repositório com submódulos:

```bash
git clone --recursive https://github.com/Henriquehnnm/Epiphyllum.git
cd Epiphyllum
```

Build típico de desktop:

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

### 2.2 Dependências não vendorizadas

As bibliotecas em `externals/` são vendorizadas como submódulos quando
aplicável. As principais dependências externas são:

- **Qt 6**: Widgets, Multimedia, Concurrent; DBus no Linux quando o frontend Qt
  está ativo; LinguistTools quando as traduções estão ativas;
- **SDL 2**, **Boost**, **SoundTouch**, **libusb**, **OpenAL-Soft**;
- **Vulkan headers e loader** para o backend Vulkan;
- opcionais: **FFmpeg**, **Cubeb**, **Discord RPC**.

### 2.3 Opções principais de CMake

As opções abaixo são as que mais afetam build, runtime e validação. A fonte da
verdade é o [`CMakeLists.txt`](../CMakeLists.txt) raiz; esta tabela documenta o
comportamento esperado.

| Opção | Default | Efeito |
|---|---:|---|
| `ENABLE_QT` | ON | frontend Qt desktop |
| `ENABLE_QT_TRANSLATION` | ON | traduções do frontend Qt |
| `ENABLE_QT_UPDATE_CHECKER` | OFF | verificador de atualizações do Qt |
| `ENABLE_SURFACE_VIEWER` | ON quando `ENABLE_QT` | ferramenta de inspeção de surfaces |
| `ENABLE_SDL2` | ON | backend de entrada SDL2 |
| `ENABLE_TESTS` | ON, exceto iOS | gera a suíte Catch2 |
| `ENABLE_ROOM` | ON, exceto Android/iOS | funcionalidade de sala dedicada |
| `ENABLE_ROOM_STANDALONE` | ON se `ENABLE_ROOM` | executável standalone de sala |
| `ENABLE_WEB_SERVICE` | ON | serviços web |
| `ENABLE_SCRIPTING` | ON | servidor RPC para scripting |
| `ENABLE_FREECAM` | depende de `ENABLE_SCRIPTING` | câmera livre via RPC |
| `ENABLE_GDBSTUB` | ON | GDB stub para aplicativos emulados |
| `ENABLE_CUBEB` | ON, exceto iOS | backend de áudio Cubeb |
| `ENABLE_OPENAL` | ON | backend de áudio OpenAL |
| `ENABLE_LIBUSB` | ON, exceto iOS | suporte a adaptador GameCube |
| `ENABLE_FFMPEG` | ON quando Qt está ativo | recursos que exigem FFmpeg |
| `ENABLE_SOFTWARE_RENDERER` | ON, exceto Android | renderer de referência em CPU |
| `ENABLE_OPENGL` | ON, exceto Apple; OFF por padrão em Linux aarch64 | backend OpenGL |
| `ENABLE_VULKAN` | ON, exceto NetBSD | backend Vulkan |
| `ENABLE_LIBRETRO` | OFF | build do core libretro |
| `ENABLE_DISCORD_RPC` | OFF | Discord Rich Presence |
| `ENABLE_MICROPROFILE` | OFF | instrumentação por microprofile |
| `ENABLE_DEVELOPER_OPTIONS` | OFF | funcionalidades para desenvolvimento |
| `ENABLE_BUILTIN_KEYBLOB` | ON | inclusão do blob de chaves padrão |
| `ENABLE_SSE42` | ON em x86_64 | otimizações SSE 4.2 |
| `ENABLE_LTO` | ON em Release, exceto MSVC | link-time optimization |
| `CITRA_USE_PRECOMPILED_HEADERS` | ON | precompiled headers |
| `CITRA_WARNINGS_AS_ERRORS` | ON | warnings como erros |
| `CITRA_ADDRESS_SANITIZE` | OFF | AddressSanitizer |
| `ENABLE_CCACHE` | OFF | ccache |
| `ENABLE_NATIVE_OPTIMIZATION` | OFF | `-march=native` |

Regras importantes:

- `ENABLE_LIBRETRO` é incompatível com várias opções: a configuração falha se
  elas forem habilitadas explicitamente;
- em build libretro, as opções incompatíveis são forçadas para OFF;
- `ENABLE_OPENGL` fica OFF por padrão em Linux aarch64;
- `ENABLE_ROOM` não é buildado em Android ou iOS;
- `ENABLE_FFMPEG` exige FFmpeg 7.x; versões 6.x e 8.x não são aceitas.

### 2.4 Alvos e módulos

A árvore `src/` é composta por:

| Diretório | Responsabilidade |
|---|---|
| `src/common/` | tipos comuns, logging, settings, serialização e utilitários |
| `src/core/` | emulação, serviços, loader, sistema de arquivos, kernel, timing, RPC |
| `src/video_core/` | PICA, rasterizer cache, shaders host, renderers e composição |
| `src/audio_core/` | Áudio HLE e LLE |
| `src/input_common/` | entrada SDL, UDP, adaptador e utilidades |
| `src/network/` | rede, Artic e salas |
| `src/web_service/` | serviços web |
| `src/citra_qt/` | frontend Qt, configuração, dumping e ferramentas |
| `src/citra_cli/` | frontend de linha de comando |
| `src/citra_meta/` | ponto de entrada comum e metadados |
| `src/citra_room*` | host de sala e executável standalone |
| `src/citra_libretro/` | adaptador do core para libretro |
| `src/android/` | frontend Android em Kotlin/JNI/Gradle |
| `src/tests/` | suíte unitária Catch2 |
| `src/installer/` | empacotamento Windows |
| `dist/` | empacotamento, ícones, temas e recursos de distribuição |
| `site/` | landing page Astro, separada do build do emulador |

O build do emulador não depende de `site/`.

## 3. Arquitetura

### 3.1 Camadas

```text
frontend (Qt, Android, libretro, CLI)
    -> core (System, serviços, loader, timing, memória)
    -> video_core e audio_core
    -> renderer backend (OpenGL, Vulkan ou software)
    -> frontend window / swapchain / mailbox
```

O núcleo de emulação não conhece detalhes de cada frontend além do contrato de
`Frontend::EmuWindow`. O frontend é responsável por entregar uma janela, o
sistema de entrada e as chamadas de boot, captura e configuração.

### 3.2 Contrato do renderer

O contrato comum dos renderers está em
`VideoCore::RendererBase`, em `src/video_core/renderer_base.h`.

Um renderer precisa implementar:

- `Rasterizer()`: devolve o rasterizer usado pelo backend;
- `SwapBuffers()`: finaliza o frame guest e produz a composição;
- `TryPresent(...)`: entrega a composição ao frontend;
- opcionalmente `PrepareVideoDumping()`, `CleanupVideoDumping()` e
  `NotifySurfaceChanged(bool second)`.

`RendererBase` concentra o que é comum a todos os backends:

- `RequestScreenshot(...)`: aceita `is_secondary`, para que a captura use o
  estado da janela capturada;
- `Settings()`: agrega pedidos de screenshot, cor de fundo e atualização de
  shader;
- `GetResolutionScaleFactor()`, `GetSampleCount()`, `EndFrame()`,
  `UpdateCurrentFramebufferLayout(...)` e estatísticas de FPS/frame.

Qualquer backend novo deve respeitar esse contrato antes de adicionar
comportamento próprio.

## 4. Pipeline de apresentação

A ordem canônica é:

```text
framebuffer guest
    -> surface de tela
    -> adaptação por tela/olho
    -> composição no layout
    -> captura/dumping, quando solicitado
    -> transporte final
```

Etapas:

1. **Renderização guest**: o PICA produz os framebuffers das telas e dos olhos.
2. **Aquisição da surface**: o renderer obtém ou atualiza uma surface de tela.
3. **Adaptação de janela por tela/olho**: cada surface é amostrada com o filtro
   escolhido em `window_adaptation_filter`.
4. **Composição**: as telas são combinadas no layout, com opacidades, tela
   adicional, cursor quando aplicável, shaders de apresentação e fundo ambiente.
5. **Captura/dumping**: screenshot e video dumping usam a mesma composição
   filtrada, em destino separado.
6. **Transporte final**: a composição é copiada para o mailbox OpenGL ou para a
   swapchain Vulkan.

Invariantes que não podem ser quebradas:

- a adaptação de janela é aplicada uma única vez por tela/olho;
- o transporte final não é uma etapa de filtragem;
- screenshots e video dumping não reaplicam o filtro de adaptação;
- a captura precisa manter o mesmo layout, dimensões e shader da apresentação;
- `filter_mode` permanece apenas como fonte de migração para
  `window_adaptation_filter`.

A análise detalhada, backend por backend, está em
[`docs/presentation_pipeline.md`](presentation_pipeline.md).

## 5. Backends gráficos

### 5.1 Prioridade

- **OpenGL** é o backend prioritário do projeto.
- **Vulkan** está em amadurecimento e é experimental.
- **Software** é um renderer de referência em CPU, não o alvo inicial dos
  filtros avançados.

### 5.2 Contrato da adaptação de janela

A resolução do filtro pedido para um filtro executável está em
`src/video_core/window_adaptation_filter.h`.

Regras principais:

- valores inválidos resolvem para `Bilinear`;
- `Bicubic` e `Lanczos` exigem passe de shader;
- `Fsr1` exige suporte ao FSR 1;
- `Nearest` e `Bilinear` usam sampler direto na composição;
- `Bicubic` e `Lanczos` usam sampler `Nearest` sobre o destino intermediário;
- `Fsr1` aplica EASU seguido de RCAS;
- `Fsr1` só se aplica a upscale entre maior que 1× e até 4× por eixo.

### 5.3 Critérios de fallback

| Situação | Resultado |
|---|---|
| `WindowAdaptationFilter` inválido | `Bilinear` |
| Backend sem passe de shader | `Bicubic` ou `Lanczos` resolvem para `Bilinear` |
| Backend sem suporte a FSR 1 | `Fsr1` resolve para `Bilinear` |
| Destino FSR 1:1 ou downscale | passe fallback bilinear para aquela tela/olho |
| Destino FSR 1 acima de 4× | passe fallback bilinear para aquela tela/olho |
| Backend software | caminho de referência; não implementar promessa de paridade sem nova validação |

O fallback precisa ser determinístico e por tela/olho em modo estéreo.

### 5.4 Estado atual por backend

| Backend | Composição | Captura | Video dumping |
|---|---|---|---|
| OpenGL | sampler direto ou passe intermediário conforme o filtro | FBO temporário e `RenderScreenshot` | `FrameDumperOpenGL` com mailbox dedicado |
| Vulkan | `PrepareDraw`, `DrawScreens`, imagens intermediárias | `TryRenderScreenshotWithHostMemory` ou `RenderScreenshotWithStagingCopy` | não implementado |
| Software | frente escala `ScreenInfo::pixels` | não conclui captura via renderer | não implementado |

Essa tabela é o estado atual, não uma promessa de paridade. Backends e
limitações devem ser registrados em `STATE.md` quando alterados.

## 6. Configuração, migração e fallback

A fonte runtime da verdade é `Settings::values`.

Pontos importantes:

- `window_adaptation_filter` substituiu `filter_mode` como seleção de filtro;
- `filter_mode` continua existindo apenas como fonte de migração;
- valor novo válido sempre prevalece;
- `filter_mode=false` migra para `Nearest`; `filter_mode=true` migra para
  `Bilinear`;
- valor novo ausente ou inválido deriva do comportamento histórico;
- `fsr_sharpness` afeta apenas o RCAS do FSR 1;
- `ambient_blur`, `ambient_blur_dim` e `ambient_blur_temporal` controlam o fundo
  ambiente;
- `pp_shader_name` e `anaglyph_shader_name` selecionam shaders de
  pós-processamento.

Chaves persistentes não devem ser reutilizadas nem ter o significado alterado.
Migrações devem preservar o comportamento anterior quando a nova chave ainda
não existe.

### Dívida conhecida

Existe uma inconsistência documental do `fsr_sharpness`: o comentário de
`src/android/app/src/main/jni/default_ini.h` e a tabela do item 4 de
`docs/presentation_pipeline.md` dizem que `0` desliga o sharpening, enquanto o
caminho do shader FSR 1 interpreta o valor como redução de nitidez em paradas.
A direção correta é a do shader; o texto e o comentário precisam ser alinhados
em ação futura.

## 7. Pontos de extensão

### 7.1 Adicionar ou alterar um filtro de janela

1. Alterar `Settings::WindowAdaptationFilter` em `src/common/settings.h`.
2. Ajustar validação, sanitização e migração em `Settings`.
3. Atualizar `VideoCore::WINDOW_ADAPTATION_FILTERS` e a resolução por
   capacidade em `src/video_core/window_adaptation_filter.h`.
4. Implementar o passe ou sampler necessário em OpenGL e Vulkan.
5. Expor a opção no Qt e considerar o JNI Android e o libretro.
6. Cobrir o comportamento com testes em `src/tests/video_core/`.

### 7.2 Adicionar um backend gráfico

1. Implementar `VideoCore::RendererBase` no novo backend.
2. Declarar corretamente `WindowAdaptationCapabilities`.
3. Implementar composição, captura e dumping, ou omitir explicitamente o que
   não for suportado.
4. Garantir fallback determinístico para o que não for suportado.
5. Registrar limitações em `STATE.md` e em
   `docs/presentation_pipeline.md`.

### 7.3 Adicionar um frontend

O frontend precisa implementar o contrato de `Frontend::EmuWindow`, integração
de entrada, boot, captura e configuração. O frontend Qt é a referência atual;
Android e libretro têm adaptações próprias.

### 7.4 Adicionar testes

Testes unitários ficam em `src/tests/`. Testes de GPU devem rodar sem GPU onde
for possível. Testes de apresentação relevantes já existem em:

- `src/tests/video_core/window_adaptation.cpp`;
- `src/tests/video_core/adaptation_cache.cpp`;
- `src/tests/video_core/final_transport.cpp`;
- `src/tests/video_core/screenshot_composition.cpp`;
- `src/tests/video_core/video_dumping_composition.cpp`.

Mudanças de pipeline precisam adicionar ou ajustar testes proporcionais ao
risco.

## 8. Validação, formatação e CI

### 8.1 Comandos locais

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

Build com sanitizer:

```bash
cmake -B build-san -DCMAKE_BUILD_TYPE=Debug -DCITRA_ADDRESS_SANITIZE=ON
cmake --build build-san
ctest --test-dir build-san
```

### 8.2 Estilo e verificações de CI

A CI e os scripts locais cobrem:

- build Linux, macOS, Windows e Android;
- build libretro;
- empacotamento e bundle;
- execução da suíte;
- formatação C/C++ com `clang-format`;
- verificação de licença e copyright;
- empacotamento de código-fonte.

Antes de abrir mudanças, execute as verificações proporcionais ao risco. Para
arquivos C/C++, use o `clang-format` do projeto.

### 8.3 Submódulos

Submódulos são obrigatórios. Um clone sem submódulos não compila. O CMake faz
uma verificação de presença de submódulos quando o código-fonte vem do Git.

## 9. Sincronização com upstream e proveniência

O Epiphyllum é um fork derivado. A política de branches, remotes, cadência,
merge, conflitos, versionamento e rollback está em
[`docs/azahar_sync.md`](azahar_sync.md).

O estado legal e a proveniência de código vendorizado, incluindo o FidelityFX
FSR 1, estão em [`docs/licenses.md`](licenses.md).

Regras permanentes:

- preservar estrutura funcional e proveniência do código Azahar/Citra;
- não reescrever nomes internos por cosmética;
- preservar copyrights históricos, atribuições, licenças e integrações externas;
- não alterar nomes ou metadados de terceiros sem necessidade funcional
  explícita e documentada;
- não criar URLs que não existam.

## 10. Dívidas e limitações conhecidas

- Android é compilado localmente (JDK 17, SDK e NDK) e no CI; o smoke test de
  execução usa o moto g15 do desenvolvedor;
- macOS não tem toolchain local; o bundle é compilado e validado pelo job
  `macos` do GitHub Actions;
- a identidade de distribuição foi concluída na F5.A7: Android vanilla
  `org.epiphyllum.emu`, bundle macOS `Epiphyllum.app` com identifier
  `org.epiphyllum.emu` e log `epiphyllum_log.txt`; o flavor `googlePlay` mantém
  `io.github.lime3ds.android` até a fase RC;
- `dist/compatibility_list` é um submódulo ligado ao Azahar;
- o backend Vulkan é experimental;
- o renderer software é referência e não possui paridade completa de captura ou
  dumping;
- a divergência de direção do `fsr_sharpness` precisa de alinhamento entre
  comentário, documentação e shader;
- o projeto não possui release oficial público no momento.

## 11. Regra de escopo atual

Durante o fechamento de uma fase, apenas correção, documentação, validação,
licença/proveniência, identidade de distribuição e fechamento entram sem
decisão explícita do desenvolvedor. Trabalho cosmético, vitrine, demonstração e
experimento continuam adiados, conforme [`AGENTS.md`](../AGENTS.md) e
[`TODO.md`](../TODO.md).

Este documento deve ser atualizado sempre que uma dessas afirmações deixar de
ser verdadeira.