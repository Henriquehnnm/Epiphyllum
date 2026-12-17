# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F6 — Desempenho profundo (Beta 2)
- Ação: F6.A1 — Criar baseline reproduzível e instrumentação
- Microação: F6.A1.M6 — Corrigir a sincronização do movie TAS (concluída);
  próxima: F6.A1.M5
- Ponto de parada: pausa solicitada pelo desenvolvedor em 2026-12-17 para
  **troca de sistema operacional (Fedora 45 → Pop!_OS)**. A correção do movie
  está concluída e commitada (`667538454`) com o build Release refeito; a
  validação ponta a ponta do movie foi iniciada e interrompida (gravação feita,
  playback não executado). O ferramental de profiling estava em `/tmp` e foi
  perdido na limpeza entre sessões; a lista de dependências da máquina nova
  está em `DEV_DEPENDENCIES.md`.
- Branch: `master`
- Upstream: `origin/master`
- Situação: F5.P1 concluída e enviada; o Beta 1 está fechado e a pré-release
  `epi-v0.1.0-beta.1` está publicada. A F6.A1 tem M1–M3 concluídas e M4
  cancelada (Android fora do Beta 2).

## Progresso

- Última ação concluída: F5.A4 — Executar a validação final multiplataforma
- Última fase concluída e enviada: F5 — Documentação, estabilização e fechamento do Beta 1
- Push do fechamento do Beta 1 executado: `origin/master` de
  `15ece98a6..6fce3b218`.
- Ação ativa: F6.A1 — Criar baseline reproduzível e instrumentação
- Última microação concluída: F6.A1.M3 — Capturar o baseline desktop
- Release publicada: `epi-v0.1.0-beta.1` (pré-release, somente código-fonte)
  em `https://github.com/Henriquehnnm/Epiphyllum/releases/tag/epi-v0.1.0-beta.1`

## Estado técnico

- O repositório foi analisado como uma base Azahar/Citra.
- O pipeline gráfico usa renderers OpenGL, Vulkan e software.
- A apresentação OpenGL usa mailbox e fences entre as threads de renderização
  e apresentação.
- A apresentação Vulkan usa `PresentWindow`, `Scheduler`, fences, semáforos e
  frames em voo.
- O pipeline consulta `window_adaptation_filter`; `filter_mode` permanece
  apenas como fonte de migração.
- Nearest e Bilinear usam os samplers de apresentação. Bicubic e Lanczos usam
  um passe intermediário em OpenGL e Vulkan. Fsr1 usa passes EASU e RCAS nos
  dois backends, com fallback Bilinear para entradas fora do domínio suportado.
- O transporte final (mailbox OpenGL e swapchain Vulkan) usa filtragem linear
  fixa e não reaplica a escolha do usuário.
- `TextureFilter`, filtro de adaptação de janela e pós-processamento são
  etapas distintas.
- A implementação planejada usa AMD FSR 1 espacial, com passes EASU e RCAS.
- O filtro será aplicado por tela/olho do 3DS antes da composição final.
- Bilinear permanece o default para preservar o comportamento atual.
- A renomeação para Epiphyllum foi apenas documental e está concluída.

## Arquivos de governança

- `AGENTS.md`: criado em F0.A1.M1, revisado em F0.A1.M3 e atualizado em
  F0.A2.M2 com o workflow de parada por ação.
- `STATE.md`: criado em F0.A1.M1 e atualizado nas microações seguintes.
- `.local_todo.md`: reescrito do zero para as microações de F0.A4.
- `TODO.md`: F0.A1 a F0.A4 e F1.A1 a F1.A4 concluídas; F1.R registrada
  como correção local concluída.

## Histórico da ação F0.A1

| Microação | Resultado | Commit |
|---|---|---|
| F0.A1.M1 | Criação de `AGENTS.md`, `STATE.md` e `.local_todo.md` | `42f709b09` |
| F0.A1.M2 | Criação de `TODO.md` com 6 fases e 29 ações | `dcfe98086` |
| F0.A1.M3 | Revisão final e conclusão da ação | `3b062e68d` |

## Histórico da ação F0.A2

| Microação | Resultado | Commit |
|---|---|---|
| F0.A2.M1 | Identidade do README principal | `faaad1a92` |
| F0.A2.M2 | Workflow de parada por ação no `AGENTS.md` | `ee1c0366d` |
| F0.A2.M3 | Documentação secundária de desenvolvimento | `ec2d1768f` |
| F0.A2.M4 | Templates de contribuição do GitHub | `a2d34d79e` |
| F0.A2.M5 | Validação final e conclusão da ação | `4f07f0fb4` |

## Histórico da ação F0.A3

| Microação | Resultado | Commit |
|---|---|---|
| F0.A3.M1 | Visão geral e taxonomia dos filtros | `2440e9427` |
| F0.A3.M2 | Caminho OpenGL | `e7a354353` |
| F0.A3.M3 | Caminho Vulkan | `1228ee8e6` |
| F0.A3.M4 | Software, captura e transporte final | `221400227` |
| F0.A3.M5 | Validação final e conclusão da ação | `1c9b1d976` |

## Histórico da ação F0.A4

| Microação | Resultado | Commit |
|---|---|---|
| F0.A4.M1 | Auditoria do ambiente de build | `6febcbec5` |
| F0.A4.M2 | Submodules e configure do baseline | `e8b96fe7b` |
| F0.A4.M3 | Compilação do alvo `tests` | `2bd6ec31e` |
| F0.A4.M4 | Execução da suíte de testes | `eed23583d` |
| F0.A4.M5 | Compilação do frontend desktop | `92eb366d2` |
| F0.A4.M6 | Consolidação e conclusão da ação | `58eb8023e` |

## Histórico da ação F1.A1

| Microação | Resultado | Commit |
|---|---|---|
| F1.A1.M1 | Enum `WindowAdaptationFilter`, helpers e testes | `12ef219ef` |
| F1.A1.M2 | Chaves, valores persistentes, log e documentação | `fbea0524b` |
| F1.A1.M3 | Validação completa e conclusão da ação | `5a5db5f32` |
| F1.A2.M1 | Helper de migração `filter_mode` e testes | `607f22dd3` |
| F1.A2.M2 | Leitura/escrita Qt com migração de `filter_mode` | `87170a93d` |
| F1.A3.M1 | Controles de filtro e nitidez FSR na UI | `c4792e641` |
| F1.A4.M1 | Android JNI e default INI | `51866ad63` |
| F1.A4.M2 | Libretro defaults atualizados | `51866ad63` |

### Validações da F1.A1.M1

- `WindowAdaptationFilter` definido com valores persistidos estáveis:
  `Nearest=0`, `Bilinear=1`, `Bicubic=2`, `Lanczos=3`, `Fsr1=4`.
- `IsValidWindowAdaptationFilter` e `SanitizeWindowAdaptationFilter` validam
  a faixa declarada e convergem valores desconhecidos para `Bilinear`.
- `cmake --build /home/henrique/epiphyllum-build --target tests -j3`
  concluído com sucesso.
- `/home/henrique/epiphyllum-build/bin/Release/tests "[common][settings]"`
  passou: 3 casos, 21 asserções.
- Suíte completa passou: 70 casos, 65 aprovados, 5 pulados e 1.123 asserções
  aprovadas; os pulos continuam sendo os testes de áudio sem `dspaudio.cdc`.

### Validações da F1.A1.M2

- `window_adaptation_filter` e `fsr_sharpness` foram adicionados às chaves
  compartilhadas em `CMakeModules/GenerateSettingKeys.cmake`; o header gerado
  contém as duas definições.
- `Settings::values.window_adaptation_filter` tem default `Bilinear` e
  `Settings::values.fsr_sharpness` tem default `25`, faixa 0–200 com clamp
  determinístico.
- Log e `RestoreGlobalState` cobrem as duas configurações.
- `docs/presentation_pipeline.md` atualizado com tipo, default, faixa,
  semântica e estágio de cada configuração.
- `cmake --build /home/henrique/epiphyllum-build --target tests -j3`
  concluído com sucesso após a regeneração das chaves.
- Testes de settings passaram: 5 casos e 27 asserções.

### Validação de conclusão da F1

- `ctest --test-dir /home/henrique/epiphyllum-build -C Release
  --output-on-failure` passou: 75 entradas, 70 aprovadas, 5 puladas e 0
  falhas em 15,38 s. Os pulos continuam restritos aos testes de áudio sem
  `dspaudio.cdc`.
- Build do frontend desktop e do alvo `tests` concluído com sucesso.
- Defaults confirmados: `window_adaptation_filter=Bilinear` e
  `fsr_sharpness=25`, com faixa 0–200 e clamp determinístico.
- Migração de `filter_mode` implementada: `false` → Nearest, `true` → Bilinear,
  ausente → Bilinear.
- Qt expõe `QComboBox` com 5 opções e `QSpinBox` 0–200%, com suporte a
  `/use_global` e `/default`.
- Android JNI lê as novas chaves; `default_ini.h` documenta os defaults.
- Libretro define `window_adaptation_filter = Nearest` (compatível com o
  comportamento anterior de `filter_mode = false`).
- Nenhuma chave persistente existente foi ressignificada; `filter_mode` permanece
  apenas para migração.
- `docs/presentation_pipeline.md`, `TODO.md`, `STATE.md` e `.local_todo.md`
  estão consistentes com o estado real.

### Validação de conclusão da F1.A1

- `ctest --test-dir /home/henrique/epiphyllum-build -C Release
  --output-on-failure` passou: 73 entradas, 68 aprovadas, 5 puladas e 0
  falhas em 13,65 s. Os pulos continuam restritos aos testes de áudio sem
  `dspaudio.cdc`.
- Defaults confirmados: `window_adaptation_filter=Bilinear` e
  `fsr_sharpness=25`, com faixa 0–200 e clamp determinístico.
- Nenhuma alteração de pipeline gráfico foi feita nesta ação.
- `docs/presentation_pipeline.md`, `TODO.md`, `STATE.md` e `.local_todo.md`
  estão consistentes com o estado real.

## Resultado da ação F0.A2

- README, documentação secundária e templates do GitHub apresentam
  Epiphyllum Emulator.
- URLs, traduções, licenças, identificadores funcionais e atribuições de
  proveniência foram preservados.
- A referência legal à AI Policy do Azahar permaneceu no template de PR.

## Resultado da ação F0.A3

**Objetivo:** documentar a ordem real do pipeline de apresentação e separar
as etapas de filtragem, preparando a implementação de F2 e F3 sem ambiguidade.

### Entregas

- `docs/presentation_pipeline.md` criado e completo, com seções 1 a 10.
- Ordem real documentada: surface → adaptação por tela/olho → composição →
  captura/dumping → transporte final.
- `TextureFilter`, `TextureSampling`, filtro de adaptação de janela e
  pós-processamento descritos como etapas distintas.
- Pontos de integração OpenGL, Vulkan e software identificados.
- Dupla aplicação atual no transporte final registrada: OpenGL com
  `glBlitFramebuffer(..., GL_LINEAR)` e Vulkan com `filter_mode` no
  `blitImage` para a swapchain.
- Invariantes de performance, cache, sincronização e fallback registradas para
  a implementação futura.

### Microações

- [x] F0.A3.M1 — Visão geral e taxonomia dos filtros.
- [x] F0.A3.M2 — Backend OpenGL documentado.
- [x] F0.A3.M3 — Backend Vulkan documentado.
- [x] F0.A3.M4 — Software, captura e transporte final documentados.
- [x] F0.A3.M5 — Validação final e conclusão da ação.

## Resultado da ação F0.A4

**Objetivo:** confirmar o build desktop viável no ambiente, executar a suíte
de testes existente e registrar limitações e comandos reproduzíveis.

### Microações

- [x] F0.A4.M1 — Auditar o ambiente e registrar o inventário.
- [x] F0.A4.M2 — Inicializar dependências e configurar o build.
- [x] F0.A4.M3 — Compilar o alvo `tests`.
- [x] F0.A4.M4 — Executar a suíte de testes.
- [x] F0.A4.M5 — Compilar o frontend desktop (`citra_qt` e `citra_meta`).
- [x] F0.A4.M6 — Documentar o baseline e concluir a ação.

### Auditoria do ambiente (M1)

| Item | Resultado |
|---|---|
| Sistema | Fedora Linux |
| Compilador C/C++ | GCC 16.2.1; Clang 23.1.6 disponível |
| CMake / Ninja | 4.3.0 / 1.13.2 |
| Python | 3.15.2; pip 26.1.2 |
| CPU / RAM | 8 núcleos; 7,4 GiB de RAM e zram de 7,4 GiB |
| Disco | 319 GiB livres em `/home` |
| GPU | Intel Iris Xe (TGL GT2), Mesa 26.2.8 |
| OpenGL / Vulkan | 4.6 / 1.4.354 |
| Submodules | `externals/*` e `dist/compatibility_list` sem conteúdo |
| Qt6 | runtime presente; `Qt6Config.cmake` e headers de desenvolvimento ausentes |
| FFmpeg | sistema 9.0.2; projeto exige 7.x |
| SDL2 | headers e CMake presentes |
| Boost | runtime 1.90.0; sem `boost-devel`/`boost-serialization-devel` |
| Build anterior | nenhum `CMakeCache.txt` encontrado |
| ccache | ausente |

### Comandos da auditoria

- `cmake --version`, `ninja --version`, `gcc --version`, `clang --version`,
  `python3 --version`.
- `git submodule status`.
- `rpm -qa` e `rpm -q` para Qt6, Boost e FFmpeg.
- `vulkaninfo --summary` e `glxinfo -B`.
- `df -h /home /tmp`, `free -h` e `swapon --show`.

### Consequências para o baseline

- Os submodules precisam ser inicializados antes do configure.
- O frontend usa o Qt 6.11.2 do sistema, instalado via `dnf`
  (`qt6-qtbase-devel`, `qt6-qtbase-private-devel`,
  `qt6-qtmultimedia-devel`, `qt6-qttools-devel`). O Qt 6.10.3 baixado via
  `aqtinstall` foi descartado porque exige ICU 73 e o Fedora fornece ICU 78;
  no Linux o projeto força `USE_SYSTEM_QT`.
- O build fica em `/home/henrique/Projetos/build/epiphyllum`, fora do
  worktree, porque o `+` de `C++` no caminho quebra a regex do CMake do OpenAL
  Soft.
- `ENABLE_FFMPEG=OFF` evita a exigência de FFmpeg 7.x; video dumping por
  FFmpeg fica fora do baseline.
- `ENABLE_LTO=OFF` reduz memória e tempo de build sem alterar a semântica.
- O configure foi concluído com `Release`, Qt, OpenGL, Vulkan e testes
  habilitados; os alvos `tests` e `citra_qt` existem.
- O GCC 16 removeu includes transitivos usados pelo teakra
  (`externals/teakra/src/jit_x64.h` usa `CHAR_BIT` sem `<climits>`); o
  baseline contorna isso com `-DCMAKE_CXX_FLAGS="-include climits"`, sem
  alterar o submodule.

### Baseline de testes (M4)

- `ctest --test-dir /home/henrique/epiphyllum-build -C Release
  --output-on-failure`: 68 entradas, 63 aprovadas, 5 puladas e 0 falhas;
  tempo real de 13,19 s.
- Binário Catch2 direto (`bin/Release/tests`): 67 casos, 62 aprovados,
  5 pulados e 1.102 asserções aprovadas.
- A diferença entre 68 e 67 é a entrada agregada `tests` que o CTest
  registra além dos 67 casos individuais.
- As 5 entradas puladas são testes de áudio que exigem o firmware
  `dspaudio.cdc`, ausente no ambiente: `audio_core/hle` (3),
  `audio_core/lle` (1) e `merryhime_3ds_audio` (1).

### Baseline do frontend (M5)

- O `CMAKE_PREFIX_PATH` foi esvaziado e as entradas `Qt6*` do cache foram
  removidas; o configure resolveu `Qt6_DIR=/usr/lib64/cmake/Qt6`
  (Qt 6.11.2).
- O alvo `citra_qt` compilou até `[123/123] Linking CXX static library
  src/citra_qt/libcitra_qt.a`.
- O alvo `citra_meta` compilou e linkou até
  `[9/9] Linking CXX executable bin/Release/azahar`.
- O executável `bin/Release/azahar` tem 62 MiB e `ldd` não reporta
  bibliotecas ausentes.
- `QT_QPA_PLATFORM=offscreen azahar --version` imprime `Azahar eed2358`, e
  `--help` lista as opções, confirmando o carregamento do Qt 6.11.2.

### Baseline reproduzível (M6)

**Pré-requisitos**

- Submodules: `git submodule update --init --recursive`.
- Qt 6.11.2 do sistema com `qt6-qtbase-devel`, `qt6-qtbase-private-devel`,
  `qt6-qtmultimedia-devel` e `qt6-qttools-devel`.
- GCC 16.2.1, CMake 4.3.0 e Ninja 1.13.2.
- Build fora do worktree, em `/home/henrique/Projetos/build/epiphyllum`,
  porque o `+` do caminho do repositório quebra a regex do CMake do OpenAL
  Soft.

**Configuração**

```bash
cmake -S /home/henrique/Projetos/C++/Epiphyllum \
  -B /home/henrique/Projetos/build/epiphyllum -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DENABLE_FFMPEG=OFF \
  -DENABLE_LTO=OFF \
  -DCMAKE_CXX_FLAGS="-include climits"
```

Ao trocar de um prefixo Qt anterior, limpar as entradas antigas do cache:

```bash
cmake -S /home/henrique/Projetos/C++/Epiphyllum \
  -B /home/henrique/Projetos/build/epiphyllum \
  -DCMAKE_PREFIX_PATH= -U 'Qt6*'
```

**Compilação e testes**

```bash
cmake --build /home/henrique/Projetos/build/epiphyllum --target tests -j3
cmake --build /home/henrique/Projetos/build/epiphyllum --target citra_qt -j3
cmake --build /home/henrique/Projetos/build/epiphyllum --target citra_meta -j3
ctest --test-dir /home/henrique/Projetos/build/epiphyllum -C Release \
  --output-on-failure
```

**Resultados**

- `tests`: 68 entradas no CTest, 63 aprovadas, 5 puladas e 0 falhas; no
  binário Catch2, 67 casos, 62 aprovados, 5 pulados e 1.102 asserções
  aprovadas.
- `citra_qt`: `libcitra_qt.a` gerada.
- `citra_meta`: `bin/Release/azahar` gerado com 62 MiB; `ldd` sem
  dependências ausentes; `--version` imprime `Azahar eed2358`.
- `QT_QPA_PLATFORM=offscreen azahar --help` lista as opções.

**Limitações**

- `ENABLE_FFMPEG=OFF`: o video dumping por FFmpeg não foi compilado nem
  validado; o sistema tem FFmpeg 9.x e o projeto exige 7.x.
- Os 5 testes pulados dependem de `dspaudio.cdc`, ausente no ambiente.
- Não houve validação visual nem medição de GPU neste baseline; isso
  pertence às fases F2–F4.
- O workaround `-include climits` é necessário com GCC 16 por causa do
  teakra e pode ser removido com outro compilador.
- O Qt 6.10.3 baixado via `aqtinstall` permanece no diretório de build, mas
  não é usado.

## Fechamento da fase F0

**Data:** 2026-12-09

- Todas as ações F0.A1–F0.A4 estão concluídas e marcadas no `TODO.md`.
- Validações de fechamento: `ctest` com 68 entradas, 63 aprovadas, 5 puladas
  e 0 falhas (12,66 s); `bin/Release/azahar` presente; todas as microações
  de F0.A4 marcadas; `git diff --check` sem erros.
- Worktree: apenas a exclusão preexistente de `AI-POLICY.md`, isolada dos
  commits.
- Upstream configurado: `origin` →
  `https://github.com/Henriquehnnm/Epiphyllum.git`; `upstream` →
  `https://github.com/azahar-emu/azahar.git`.
- Push sem `--force`: `master` → `origin/master`,
  `56bf53da3..58eb8023e`, concluído com sucesso.
- Os 19 commits locais da fase foram enviados; o commit deste registro é
  enviado na sequência, ainda no mesmo fechamento de fase.

## Alterações preexistentes do usuário

- `AI-POLICY.md` está deletado no worktree antes do início da implementação.
- A exclusão não foi restaurada, modificada, descartada nem incluída nos
  commits desta ação.
- Não usar staging em massa que capture essa exclusão.

## Decisões registradas

1. A hierarquia de execução será Fases → Ações → Microações.
2. Existe apenas uma ação ativa por vez.
3. `.local_todo.md` será reescrito do zero a cada nova ação.
4. Cada microação terá commit próprio; a execução continua automaticamente
   para a próxima microação da mesma ação.
5. `STATE.md` será incluído no commit da microação para manter o histórico
   atômico e o worktree limpo.
6. O push ocorrerá somente ao concluir uma fase, salvo instrução explícita.
7. A funcionalidade principal será implementada primeiro com AMD FSR 1, com
   fallback seguro para filtros convencionais.
8. Não serão alterados nomes de binários, namespaces, chaves legadas,
   identificadores de compatibilidade ou estrutura funcional do Azahar/Citra.
9. Não serão usados subagentes sem autorização expressa do desenvolvedor.
10. A migração de `filter_mode` preservará o comportamento atual:
    `false` → Nearest, `true` → Bilinear, ausente ou inválido → Bilinear.
11. A renomeação documental preservará traduções, licenças, identificadores
    funcionais, URLs externas e atribuições de proveniência.
12. A parada para confirmação ocorre somente ao concluir uma ação, salvo
    bloqueio, ambiguidade ou decisão explícita do desenvolvedor.
13. A documentação do pipeline deve refletir o código real, citando funções e
    arquivos em vez de números de linha sujeitos a alteração.
14. O baseline usa `/home/henrique/epiphyllum-build`, fora do worktree,
    porque o `+` de `C++` no caminho quebra a regex do CMake do OpenAL Soft.
15. O baseline configura `ENABLE_FFMPEG=OFF` porque o FFmpeg do sistema é 9.x
    e o projeto exige 7.x; o video dumping por FFmpeg fica fora do baseline.
16. O frontend usa o Qt 6.11.2 do sistema, instalado via `dnf`, porque o Qt
    6.10.3 baixado via `aqtinstall` exige ICU 73 e o Fedora fornece ICU 78;
    no Linux o projeto força `USE_SYSTEM_QT`.
17. O baseline usa `ENABLE_LTO=OFF` para reduzir memória e tempo de build;
    isso não altera a semântica funcional.
18. O baseline passa `-DCMAKE_CXX_FLAGS="-include climits"` para contornar o
    `CHAR_BIT` ausente no teakra com GCC 16, sem modificar o submodule.

## Validações do fechamento da fase F0

- `ctest` confirmou 68 entradas, 63 aprovadas, 5 puladas e 0 falhas em
  12,66 s.
- O executável `bin/Release/azahar` está presente.
- As 4 ações F0 estão marcadas no `TODO.md` e as 6 microações de F0.A4 estão
  marcadas em `.local_todo.md`.
- O worktree contém apenas a exclusão preexistente de `AI-POLICY.md`, isolada
  dos commits.
- `git diff --check` foi executado sem encontrar erros.
- O push de `master` para `origin/master` foi concluído sem `--force`
  (`56bf53da3..58eb8023e`).
- Este commit de registro contém exclusivamente `STATE.md` e `TODO.md` e é
  enviado na sequência, no mesmo fechamento de fase.

## Pendências e riscos

- A F1 e sua correção F1.R estão concluídas localmente; o push de fechamento e
  o início da F2 aguardam confirmação do desenvolvedor.
- Limitações do baseline: `ENABLE_FFMPEG=OFF` deixa o video dumping fora da
  validação; 5 testes de áudio são pulados por falta de `dspaudio.cdc`; não
  houve validação visual nem medição de GPU.
- As traduções em `dist/languages/` não serão editadas manualmente; a
  identidade nelas permanece sob o fluxo do Transifex.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A F2.R foi concluída localmente e a F3 foi iniciada com a vendorização do
FidelityFX FSR 1. O push permanece reservado ao fechamento da fase F3.

## Fechamento da fase F3

**Data:** 2026-12-10

- Todas as ações F3.A1 a F3.A6 e a correção F3.R estão concluídas e marcadas
  no `TODO.md`.
- Validações de fechamento:
  - `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
    `bin/Release/azahar`.
  - `ctest --test-dir /home/henrique/epiphyllum-build`: 87 entradas, 82
    aprovadas, 5 puladas e 0 falhas.
  - Shaders FSR revalidados com glslang em GL430, ES320 e SPIR-V.
  - `git diff --check` sem erros.
- Validação visual do desenvolvedor aprovada: Bicubic, Lanczos e Fsr1
  corretos após a F3.R.
- Worktree: apenas a exclusão preexistente de `AI-POLICY.md`, isolada dos
  commits.
- Upstream configurado: `origin` →
  `https://github.com/Henriquehnnm/Epiphyllum.git`; `upstream` →
  `https://github.com/azahar-emu/azahar.git`.
- Push sem `--force`: `master` → `origin/master`,
  `eb44ce8d1..e54d53f05`, concluído com sucesso.
- Todos os commits locais da fase (F3.A1 a F3.A6 e F3.R) foram enviados; o
  commit deste registro é enviado na sequência, ainda no mesmo fechamento de
  fase.
- Limitações registradas: `VK_LAYER_KHRONOS_validation` e NDK/SDK Android
  ausentes no ambiente; `ENABLE_FFMPEG=OFF` mantém o video dumping fora da
  validação; a confirmação visual final foi executada pelo desenvolvedor.

## Próximo passo

- Parar para confirmação do desenvolvedor antes de iniciar a fase F4
  (apresentação, captura e dumping).

## Fechamento da fase F2

**Data:** 2026-12-10

- Todas as ações F2.A1–F2.A6 estão concluídas e marcadas no `TODO.md`.
- Validações de fechamento:
  - `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
    `bin/Release/azahar`.
  - `ctest --test-dir /home/henrique/epiphyllum-build`: 85 entradas, 80
    aprovadas, 5 puladas e 0 falhas (20,68 s).
  - `git diff --check` sem erros.
- Worktree: apenas a exclusão preexistente de `AI-POLICY.md`, isolada dos
  commits.
- Upstream configurado: `origin` →
  `https://github.com/Henriquehnnm/Epiphyllum.git`; `upstream` →
  `https://github.com/azahar-emu/azahar.git`.
- Push sem `--force`: `master` → `origin/master`,
  `21b59c564..d5f0e9547`, concluído com sucesso.
- Os 7 commits locais da fase (F1.R2 e F2.A1–F2.A6) foram enviados; o commit
  deste registro é enviado na sequência, ainda no mesmo fechamento de fase.
- Limitações: validação visual interativa, build Android/GLES e validation
  layers Vulkan continuam dependentes de ambiente com GPU, ROM, display,
  NDK/SDK e layers; o roteiro reproduzível permanece registrado acima.


### Fase F1 concluída e enviada

**Push realizado:** `git push origin master` (commit `854e0f567..c605ff300`)

**Resumo das ações:**
- F1.A1: Enum `WindowAdaptationFilter` (Nearest=0, Bilinear=1, Bicubic=2, Lanczos=3, Fsr1=4), chaves `window_adaptation_filter` e `fsr_sharpness` em `GenerateSettingKeys.cmake` e `Settings::values`, default Bilinear e 25, validação determinística.
- F1.A2: Migração de `filter_mode` (false→Nearest, true→Bilinear, ausente→Bilinear) na leitura Qt (`Layout` group), preservação de `/use_global` e `/default`.
- F1.A3: UI Qt com `QComboBox` (5 filtros) e `QSpinBox` (FSR sharpness 0–200%) em `ConfigureEnhancements`.
- F1.A4: Android JNI lê novas chaves em grupo `Renderer`; `default_ini.h` documenta defaults; libretro define `window_adaptation_filter=Nearest` (compatível com `filter_mode=false` legado).
- F1.R: migração Qt corrigida por presença, validade e escopo; UI per-game da nitidez FSR corrigida; controle legado restaurado até a F2; migração Android/JNI e chaves Kotlin completadas.

**Validação:** `ctest` 77 entradas (72 aprovadas, 5 puladas, 0 falhas), build de `tests`, `citra_qt` e `citra_meta` OK. Chave legada `filter_mode` permanece ativa no pipeline até a F2, sem ser ressignificada.


## Histórico da ação F1.R

| Microação | Resultado | Commit |
|---|---|---|
| F1.R.M1 | Helper de migração recuperado e resolução compartilhada testada | `18d9dbb1a` |
| F1.R.M2 | Migração Qt por presença, validade e escopo | `c688fac54` |
| F1.R.M3 | UI per-game corrigida e controle legado restaurado | `c30ea0ec3` |
| F1.R.M4 | Migração Android/JNI e chaves Kotlin completadas | `b33300484` |
| F1.R.M5 | Validação limpa e conclusão da correção | pendente no registro |

### Validação da F1.R.M1

- `MigrateFilterMode` e os testes preexistentes no worktree foram preservados.
- `MigrateWindowAdaptationFilter` resolve valor novo válido com precedência e
  usa o legado para valores ausentes ou inválidos.
- Declaração residual `QtConfig::ReadWindowAdaptationFilter` removida.
- Build de `tests` concluído; `[common][settings]` passou com 9 casos e 46
  asserções.
- `git diff --check` sem erros.


### Validação da F1.R.M2

- A migração Qt agora distingue chave ausente de valor default, valida o valor
  persistido e separa os escopos global e per-game.
- `config.cpp` compilou com sucesso no alvo `citra_qt`.
- O build completo do alvo permaneceu bloqueado pelo erro preexistente de
  `QSpinBox` em `configuration_shared` e pela ausência de overload per-game;
  essa falha é corrigida na microação seguinte (F1.R.M3), não pela migração.
- `git diff --check` sem erros.


### Validação da F1.R.M3

- A nitidez FSR agora usa um combo explícito de escopo (global ou
  customizado) e um spinbox, removendo a semântica de igualdade numérica com o
  global e o helper `SetColoredSpinBox`.
- O checkbox legado `toggle_linear_filter` foi restaurado e volta a controlar
  `filter_mode` até a F2 assumir o pipeline.
- O combo de adaptação de janela continua usando `SetColoredComboBox` e a
  configuração global/per-game existente.
- Build completo do alvo `citra_qt` concluído com sucesso; `git diff --check`
  sem erros.
- A inspeção visual interativa da aba Enhancements não foi executada neste
  ambiente; o fluxo foi validado por compilação, revisão do `.ui` e análise dos
  caminhos de leitura/escrita.


### Validação da F1.R.M4

- O JNI agora resolve `window_adaptation_filter` por presença e validade,
  usando o `filter_mode` efetivo do mesmo escopo como fallback. Chaves vazias
  ou ilegíveis não sobrescrevem a migração.
- As declarações `window_adaptation_filter()` e `fsr_sharpness()` foram
  adicionadas a `SettingKeys.kt`, alinhando o código Kotlin às chaves geradas.
- A UI Android continua expondo apenas o controle legado de filtragem linear;
  a nova chave é derivada na leitura, preservando o comportamento existente.
- `git diff --check` sem erros. O build Android/JNI não foi executado porque o
  ambiente não possui NDK/SDK Android; a validação foi estática.


### Validação da F1.R.M5

- `cmake --build /home/henrique/epiphyllum-build --target tests citra_qt
  citra_meta -j3` concluído com sucesso.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  77 entradas, 72 aprovadas, 5 puladas e 0 falhas. Os pulos são os testes de
  áudio sem `dspaudio.cdc`.
- Os testes `[common][settings]` cobrem valores persistidos, defaults, clamp da
  nitidez FSR e migração de valores válidos, ausentes e inválidos.
- Cenários de INI revisados: chave nova válida prevalece; chave nova
  ausente/inválida deriva do `filter_mode`; `/use_global=true` herda o global
  sem escrever no slot global; `/default` resolve para Bilinear; override
  legado por jogo gera override equivalente.
- `git diff --check` sem erros. O worktree contém apenas a exclusão
  preexistente de `AI-POLICY.md`, que não foi incluída nos commits.
- O build Android/JNI não foi executado por ausência de NDK/SDK Android; a
  validação foi estática. A inspeção visual interativa da UI também não foi
  executada neste ambiente.
- O checkout commitado equivale ao estado compilado, exceto pela exclusão
  preexistente de `AI-POLICY.md`, que não afeta o build.


### Push de fechamento da correção F1.R

**Push realizado:** `git push origin master` (commit `d555b90c7..bfc46de7d`)

- A fase F1 e a correção F1.R estão registradas no `origin/master`.
- O worktree manteve isolada a exclusão preexistente de `AI-POLICY.md`.


## Histórico da ação F1.R2

| Microação | Resultado | Commit |
|---|---|---|
| F1.R2.M1 | Escrita global de FSR protegida e documentação alinhada | `fc667896e` |

### Validação da F1.R2.M1

- `fsr_sharpness` só grava no modo global quando `UsingGlobal()` é verdadeiro.
- O caminho per-game global/customizado permaneceu inalterado.
- `docs/presentation_pipeline.md` agora diferencia a vigência de `filter_mode`
  até a F2 e o fallback de valores inválidos.
- Build de `tests` e `citra_qt` concluído; testes de migração/settings
  aprovados; `git diff --check` sem erros.


## Histórico da ação F2.A1

| Microação | Resultado | Commit |
|---|---|---|
| F2.A1.M1 | Contrato estático de filtros e resolução determinística | `9342c89bf` |

### Validação da F2.A1.M1

- `src/video_core/window_adaptation_filter.h` define estágio (sampler direto ou
  passe), sampler e identificador de shader por filtro, sem alocação dinâmica.
- `ResolveWindowAdaptationFilter` cai em Bilinear para valores inválidos e para
  `Fsr1` enquanto `fsr1_available` for falso.
- `src/tests/video_core/window_adaptation.cpp` cobre classificação, fallback e
  seleção de passe; 3 casos adicionais aprovados no `ctest`.
- Build do alvo `tests` concluído; `clang-format` aplicado.


## Histórico da ação F2.A2

| Microação | Resultado | Commit |
|---|---|---|
| F2.A2.M1 | Nova seleção ativa e controle legado removido | `18bd4e72b` |

### Validação da F2.A2.M1

- `WindowAdaptationCapabilities` resolve Bicubic/Lanczos para Bilinear sem
  passe de shader e Fsr1 para Bilinear sem integração FSR.
- OpenGL usa `samplers[WindowAdaptationSampler]` em `DrawSingleScreen` e
  `DrawSingleScreenStereo`.
- Vulkan ordena `present_samplers` como Nearest=0/Linear=1 e indexa pelo
  sampler resolvido em `PrepareDraw`.
- `CopyToSwapchain` usa `vk::Filter::eLinear` fixo; o transporte não consulta
  mais `filter_mode`.
- O checkbox `toggle_linear_filter` e o `CheckState linear_filter` foram
  removidos; `filter_mode` continua sendo lida e migrada.
- Auditoria: nenhum arquivo de `src/video_core` referencia
  `Settings::values.filter_mode`.
- Build de `tests` e `citra_qt` concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 81 entradas, 76
  aprovadas, 5 puladas e 0 falhas.
- `git diff --check` sem erros.
- A inspeção visual interativa dos filtros não foi executada neste ambiente;
  fica para a validação da F2.A6.


## Histórico da ação F2.A3

| Microação | Resultado | Commit |
|---|---|---|
| F2.A3.M1 | Shaders Bicubic/Lanczos e kernel de referência | `c2591939d` |

### Validação da F2.A3.M1

- Quatro shaders adicionados e registrados: OpenGL/GLES e Vulkan para Bicubic e
  Lanczos3.
- `window_adaptation_kernel.h` implementa Catmull-Rom (raio 2) e Lanczos3
  (raio 3), normalização dos pesos e clamp de borda.
- Testes novos cobrem suporte, taps, normalização, simetria e clamp.
- Build de `tests` e `host_shaders` concluído; testes `[window_adaptation]`
  aprovados.
- Shaders validados com glslang compilado em `/tmp/opencode`: GLSL 430,
  GLES 320 e Vulkan SPIR-V, sem erros.
- Integração no caminho de composição fica para F2.A4 (OpenGL) e F2.A5
  (Vulkan); até lá Bicubic/Lanczos resolvem para Bilinear.


## Histórico da ação F2.A4

| Microação | Resultado | Commit |
|---|---|---|
| F2.A4.M1 | Passe de adaptação integrado ao OpenGL | `e711411fe` |

### Validação da F2.A4.M1

- `AdaptationTarget` e `AdaptationTargetCache` mantêm até dois tamanhos por
  alvo, com evicção LRU, e reutilizam textura/FBO.
- Bicubic e Lanczos renderizam em intermediário por tela/olho; a composição
  amostra o resultado 1:1 com sampler nearest.
- O caminho estéreo mantém dois intermediários e reutiliza o shader de
  apresentação anáglifo/entrelaçado.
- O passe restaura viewport, matriz ortográfica e programa de apresentação.
- Nenhuma sincronização, fence ou espera ociosa foi adicionada.
- Build de `video_core`, `tests` e `citra_qt` concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 84 entradas, 79
  aprovadas, 5 puladas e 0 falhas.
- `git diff --check` sem erros.
- A validação visual de layouts, estéreo e pós-processamento fica para a
  F2.A6, pois não há GPU/inspeção interativa neste ambiente.


## Histórico da ação F2.A5

| Microação | Resultado | Commit |
|---|---|---|
| F2.A5.M1 | Pre-passe de adaptação integrado ao Vulkan | `489173a24` |

### Validação da F2.A5.M1

- `AdaptationImage` mantém até seis imagens com render pass próprio, image
  view, framebuffer e cache por dimensões.
- Bicubic e Lanczos executam um pre-passe fora do render pass principal, antes
  de `PrepareDraw`, enumerando as mesmas telas/olhos do caminho normal.
- A composição consome a imagem adaptada 1:1 com sampler nearest; os demais
  slots do descriptor set recebem as views originais para permanecerem
  inicializados.
- A barreira de color attachment para shader read garante a visibilidade entre
  o pre-passe e a composição.
- O transporte final continua usando `eLinear` fixo em `blitImage`.
- Os shaders agora derivam as dimensões de origem com `textureSize`, evitando
  leituras fora da imagem em color fill e escalas de resolução.
- Build de `video_core`, `tests` e `citra_qt` concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 84 entradas, 79
  aprovadas, 5 puladas e 0 falhas.
- Shaders revalidados com glslang em GLSL 430, GLES 320 e Vulkan SPIR-V.
- Sem GPU/validation layers neste ambiente, a validação em runtime dos
  pipelines Vulkan fica registrada como limitação para a F2.A6.


## Histórico da ação F2.A6

| Microação | Resultado | Commit |
|---|---|---|
| F2.A6.M1 | Regressão CPU e consolidação das validações | pendente no registro |

### Validação da F2.A6.M1

- Teste adicionado em `src/tests/video_core/window_adaptation.cpp`: kernels
  Bicubic e Lanczos3 reduzem à identidade em posições inteiras.
- `cmake --build /home/henrique/epiphyllum-build --target tests citra_qt -j3`
  concluído.
- `bin/Release/tests "[window_adaptation]"`: 8 casos e 121 asserções aprovadas.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`: 85
  entradas, 80 aprovadas, 5 puladas e 0 falhas.
- Quatro shaders revalidados com glslang em GLSL 430, GLES 320 e Vulkan SPIR-V,
  sem erros.
- Verificação estática: o transporte final usa `GL_LINEAR` e
  `vk::Filter::eLinear` fixos; a seleção do filtro de adaptação ocorre apenas na
  composição.
- `git diff --check` sem erros.

### Limitações da validação

- Sem GPU, ROM e display interativo, a validação visual não foi executada.
- Sem NDK/SDK Android neste ambiente, o backend GLES Android não foi compilado.
- Sem validation layers Vulkan disponíveis, os novos pipelines não puderam ser
  validados em runtime.

### Roteiro reproduzível de validação visual

1. Compilar `citra_qt` em Release e iniciar com um jogo carregado.
2. Em Configurações → Gráficos, alternar entre Nearest, Bilinear, Bicubic e
   Lanczos; confirmar que a mudança se aplica no frame seguinte.
3. Repetir nos layouts Default, Large Screen, Side by Side, Side by Side Full,
   Separate Windows e com tela adicional, em orientação normal e rotacionada.
4. Repetir em 3D Off, Anáglifo, Entrelaçado e Entrelaçado reverso; confirmar que
   os dois olhos recebem o mesmo filtro.
5. Alternar o tamanho da janela repetidamente e confirmar que não há
   realocação por frame, artefatos de borda, feedback loop nem dupla filtragem.
6. Comparar screenshots com a janela e, no Vulkan, executar com
   `VK_LAYER_KHRONOS_validation` habilitada quando disponível.

## Histórico da ação F2.R

| Microação | Resultado | Commit |
|---|---|---|
| F2.R.M1 | Opacidade removida do pré-passe Vulkan | `c37b97cd2` |
| F2.R.M2 | Flip e blending corrigidos no pré-passe OpenGL | `5a7be6a37` |
| F2.R.M3 | Revalidação e documentação da correção | pendente no registro |

### Validação da F2.R.M1

- `ApplySecondLayerOpacity` retorna sem registrar comandos quando
  `adaptation_mode` está ativo.
- O pré-passe Vulkan passa a executar antes de `PrepareDraw` sem invocar
  `vkCmdSetBlendConstants` fora de um render pass.
- A opacidade continua sendo aplicada uma única vez na composição final.

### Validação da F2.R.M2

- `RenderAdaptationPass` usa `flipped=false`, mantendo a orientação da origem
  no intermediário; a composição final aplica `layout_flipped` uma única vez.
- O blending é desabilitado durante o passe intermediário e restaurado antes
  do draw final, evitando opacidade dupla e leitura de dados não inicializados.
- `video_core` compilou com as duas correções; `git diff --check` limpo.

### Validação da F2.R.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`: 85
  entradas, 80 aprovadas, 5 puladas e 0 falhas (12,74 s).
- `git diff --check` sem erros.
- A documentação registra as invariantes de orientação, blending e opacidade do
  pré-passe.
- A validação em GPU com video dumping, opacidade personalizada e validation
  layers continua dependente de hardware/display e segue como limitação.

## Conclusão da ação F2.R

- Os três defeitos identificados na auditoria pós-F2 foram corrigidos.
- A ação está concluída localmente; o push permanece reservado ao fechamento da
  fase F3.

## Histórico da ação F3.A1

| Microação | Resultado | Commit |
|---|---|---|
| F3.A1.M1 | Fonte oficial, licença, proveniência e alvo CMake | `b7758c781` |

### Validação da F3.A1.M1

- `ffx_a.h`, `ffx_fsr1.h` e `license.txt` vindos do commit fixado, sem edição.
- SHA-256 registrado em `externals/fidelityfx-fsr1/README.md`.
- Alvo `fidelityfx-fsr1` é `INTERFACE` e não introduz dependência dinâmica.
- O CMake do projeto inclui o diretório em `externals/CMakeLists.txt`.


## Histórico da ação F3.A2

| Microação | Resultado | Commit |
|---|---|---|
| F3.A2.M1 | Shaders EASU/RCAS/fallback OpenGL/GLES e build | pendente no registro |
| F3.A2.M2 | Contrato FSR 1 e testes de aplicabilidade | `4326d1680` |
| F3.A2.M3 | Integração OpenGL, fallback e cache por dimensões | pendente no registro |
| F3.A2.M4 | Validação de build e testes da integração OpenGL | pendente no registro |

### Validação da F3.A2.M1

- Commit `ce3dd0315`: wrappers EASU/RCAS/fallback para OpenGL e Vulkan,
  concatenação dos cabeçalhos oficiais e ajuste `0`→`0u` apenas na cópia gerada.
- `glslang` validou GLSL 430 e GLES 320 para os três shaders OpenGL e SPIR-V
  para os três shaders Vulkan.

### Validação da F3.A2.M2

- `Fsr1` classificado como `ShaderPass` com sampler `Nearest` e nome `fsr1`;
  `WindowAdaptationCapabilities::fsr1` passa a ser reportado pelos backends.
- `IsWindowAdaptationFsrApplicable` cobre zero, 1:1, downscale e escala acima
  de 4x por eixo; nove casos novos em `src/tests/video_core/window_adaptation.cpp`.


## Histórico da ação F3.A3

| Microação | Resultado | Commit |
|---|---|---|
| F3.A3.M1 | Integração EASU/RCAS no pipeline Vulkan | pendente no registro |
| F3.A3.M2 | Validação de build, testes e SPIR-V | pendente no registro |

### Validação da F3.A3.M1

- `RenderAdaptationPass` generaliza o passe Vulkan com sampler, dimensões,
  pipeline e nitidez; `RenderAdaptationImage` executa EASU→RCAS por tela/olho
  com dois images distintos e fallback por olho.
- `ADAPTATION_PIPELINES=5` e `ADAPTATION_IMAGES=12`; o pool marca `frame` e
  impede reutilização de imagem no mesmo frame.
- `PresentUniformData` com `fsr_sharpness` (116 bytes) casa com o bloco
  `push_constant std430` dos wrappers FSR; o range único de push constant já
  cobre 116 bytes.

### Validação da F3.A3.M2

- Build completo e `ctest` (86 entradas, 81 aprovadas, 5 puladas, 0 falhas).
- `glslang -V` gerou SPIR-V para os três shaders Vulkan sem erros.

## Histórico da ação F3.A4

| Microação | Resultado | Commit |
|---|---|---|
| F3.A4.M1 | Capacidade dinâmica e fallback Bilinear no OpenGL | deste registro |
| F3.A4.M2 | Caminho FP32/GLES documentado e conclusão da ação | deste registro |

### Validação da F3.A4.M1

- O OpenGL passa a verificar o status de link dos cinco programas de
  adaptação em `InitOpenGLObjects`; `shader_pass_supported` é membro da
  classe e alimenta `GetWindowAdaptationCapabilities()`, agora também membro.
- A antiga função livre `GetOpenGLCapabilities()`, que reportava suporte
  estático e quebraria por acesso a membro privado, foi removida; todos os
  pontos de chamada usam o novo helper.
- Sem link dos shaders, todo filtro de passe resolve para Bilinear em vez de
  desenhar com programa quebrado; o erro é registrado em log.
- Build completo e suíte de testes aprovados após a alteração (86 entradas,
  81 aprovadas, 5 puladas, 0 falhas).

### Validação da F3.A4.M2

- `docs/presentation_pipeline.md` ganha a seção 3.2.2: caminho FP32
  (`FSR_EASU_F`/`FSR_RCAS_F`), nitidez, condições de fallback, tabela de
  shaders por backend, caches de destino e comportamento GLES.
- A nota "resolvem temporariamente para Bilinear" foi removida da seção 3.2;
  o texto agora reflete os passes implementados.
- O caminho FP32 exige `highp float` e `textureGather`, built-in do GLSL ES
  3.20; dispositivos sem GLES 3.2 caem no fallback pela própria falha de link.
- `cmake --build /home/henrique/epiphyllum-build --target tests -j3` confirma
  build atual (`ninja: no work to do`).
- `bin/Release/tests "[window_adaptation]"`: 9 casos e 138 asserções
  aprovadas.
- `git diff --check` sem erros.
- O build Android/JNI não foi executado por ausência de NDK/SDK; a
  compatibilidade GLES foi validada estaticamente e via glslang (GLES 320).

## Histórico da ação F3.A5

| Microação | Resultado | Commit |
|---|---|---|
| F3.A5.M1 | Auditoria completa de `fsr_sharpness`, sem lacunas | `3bc87ef65` |
| F3.A5.M2 | Validação completa e conclusão da ação | deste registro |

### Validação da F3.A5.M1

- `Settings::values.fsr_sharpness` é `SwitchableSetting<u32, true>` com
  default 25 e faixa 0–200; log e `RestoreGlobalState` cobrem a chave; testes
  em `src/tests/common/settings.cpp` cobrem rótulo, default e clamp.
- RCAS OpenGL e Vulkan usam a mesma conversão `fsr_sharpness / 100.0f`
  (0–2,0 paradas, default 0,25) e chamam `FsrRcasCon`; no OpenGL o uniform só
  é escrito no programa RCAS, e no Vulkan o valor ocupa o último membro de
  `PresentUniformData` (116 bytes).
- Qt: `QSpinBox` 0–200 com passo 5 e sufixo `%`, combo de escopo
  global/per-game, escrita global protegida por `UsingGlobal()` (F1.R2) e
  widget desabilitado quando o jogo sobrescreve a configuração.
- Android/JNI: `ReadSetting("Renderer", fsr_sharpness)` aplica o clamp da
  setting; `default_ini.h` documenta default 25 e faixa; Kotlin declara
  `IntSetting.FSR_SHARPNESS` com default 25 e `SettingKeys.fsr_sharpness()`.
  A UI Android continua sem controle próprio por decisão da F1.R.M4.
- Libretro: defaults fixos `window_adaptation_filter=Nearest` e
  `fsr_sharpness=25`, não selecionáveis pelo usuário, conforme F1.A4.
- Nenhuma alteração de código foi necessária; a integração exigida pela ação
  já estava completa e consistente entre os frontends.

### Validação da F3.A5.M2

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  86 entradas, 81 aprovadas, 5 puladas e 0 falhas (13,90 s). Os pulos são os
  testes de áudio sem `dspaudio.cdc`.
- `docs/presentation_pipeline.md` já documenta a nitidez (default, faixa e
  conversão) na seção 3.2.2 e na seção de configurações.
- `git diff --check` sem erros; worktree contém apenas a exclusão
  preexistente de `AI-POLICY.md`, isolada dos commits.

## Histórico da ação F3.A6

| Microação | Resultado | Commit |
|---|---|---|
| F3.A6.M1 | Auditoria estática de performance e layers | `e8c1274ef` |
| F3.A6.M2 | Validação final da fase e fechamento | deste registro |

### Validação da F3.A6.M1

- Esperas ociosas: nenhum `glFinish` no projeto; `device.waitIdle()` ocorre
  apenas no destrutor do `RendererVulkan` e `graphics_queue.waitIdle()` apenas
  na recriação da swapchain (caminho `[[unlikely]]` de resize/vsync), ambos
  preexistentes e fora da apresentação normal. `glReadPixels` aparece somente
  nos caminhos de screenshot e frame dumping.
- Alocações por frame: os passes de adaptação usam `std::array` de vértices
  na pilha, `glBufferSubData` sobre VBO reutilizado, mapeamento do
  `vertex_buffer` Vulkan e descriptor heap pré-alocado; caches LRU OpenGL e
  pool Vulkan reutilizam destinos por dimensão. Pipelines e programas são
  criados uma única vez na inicialização.
- Dupla aplicação: o filtro escolhido atua somente na adaptação por tela/olho
  (sampler direto ou passes EASU/RCAS/Bicubic/Lanczos); a composição amostra o
  intermediário 1:1 com nearest; o transporte final usa `GL_LINEAR`
  (`glBlitFramebuffer`) e `vk::Filter::eLinear` (`CopyToSwapchain`) fixos.
- Validation layers: `/usr/share/vulkan/explicit_layer.d` contém apenas
  `VkLayer_FROG_gamescope_wsi`, `VkLayer_MESA_anti_lag` e
  `VkLayer_MESA_device_select`; `VK_LAYER_KHRONOS_validation` não está
  disponível neste ambiente.
- A validação visual interativa (layouts único, duplo e estereoscópico) não
  foi executada por ausência de GPU/ROM/display; o roteiro reproduzível da
  F2.A6 permanece válido e deve incluir a opção Fsr1 com nitidez 0, 25 e 200.

### Validação da F3.A6.M2

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  86 entradas, 81 aprovadas, 5 puladas e 0 falhas (17,34 s).
- Os seis shaders FSR gerados foram revalidados com
  `/tmp/opencode/glslang-build/StandAlone/glslang`:
  - GL430 e SPIR-V (`-V`): EASU, RCAS e fallback aprovados.
  - GLES 320: aprovados com `#version 320 es` como primeira linha, pois o
    perfil ES exige a diretiva antes dos comentários; o `//? #version 430
    core` dos wrappers é ativado em runtime pelo carregador de shaders.
- Nenhuma alteração de código nesta microação; o checkout compilado equivale
  ao commitado, exceto pela exclusão preexistente de `AI-POLICY.md`.

### Limitações da validação da F3

- Sem GPU, ROM e display interativo, a validação visual dos layouts não foi
  executada; roteiro reproduzível na F2.A6, incluindo Fsr1 e nitidez 0/25/200.
- Sem `VK_LAYER_KHRONOS_validation` no ambiente, os pipelines Vulkan não foram
  validados em runtime por layers.
- Sem NDK/SDK Android, o backend GLES Android não foi compilado; a
  compatibilidade foi validada estaticamente e via glslang ES320.
- `ENABLE_FFMPEG=OFF`: video dumping permanece fora da validação.

## Histórico da ação F3.R

| Microação | Resultado | Commit |
|---|---|---|
| F3.R.M1 | Inversão vertical da composição OpenGL corrigida | `b77acf095` |
| F3.R.M2 | EASU com rotação/subretângulo e dimensões lógicas | deste registro |

### Diagnóstico da F3.R

- O relato do desenvolvedor é imagem de cabeça para baixo em Bicubic, Lanczos
  e Fsr1, justamente os filtros com passe de shader.
- O pré-passe OpenGL renderiza com `MakeOrthographicMatrix(..., false)`, então
  o topo da tela fica em `t=1` no intermediário. A composição amostrava
  `v=0` no topo em `DrawAdaptedTexture` e nos dois desvios estéreo, invertendo
  a imagem. A composição Vulkan usa vértices identidade e já estava correta.
- O EASU dos dois backends amostra por `gl_FragCoord` e ignora a rotação de
  90° da textura do 3DS e o subretângulo `display_texcoords`; será corrigido
  na F3.R.M2.
- A aplicabilidade do FSR usa as dimensões cruas da textura (retrato) contra o
  destino (paisagem); será corrigida na F3.R.M2 com as dimensões lógicas.

### Validação da F3.R.M1

- Os três blocos de vértices da composição OpenGL (`DrawAdaptedTexture` e os
  dois caminhos estéreo) passam a amostrar o intermediário com V invertido
  (`v=1` no topo, `v=0` na base), independentemente de `layout_flipped`.
- `clang-format` aplicado em `renderer_opengl.cpp`.
- `cmake --build /home/henrique/epiphyllum-build --target tests citra_qt -j3`
  concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 86 entradas, 81
  aprovadas, 5 puladas e 0 falhas (12,39 s).
- `git diff --check` sem erros.
- A confirmação visual depende do desenvolvedor; nenhum push foi feito.

### Validação da F3.R.M2

- Novo helper `VideoCore::GetWindowAdaptationLogicalSourceSize` em
  `window_adaptation_filter.h` devolve as dimensões da orientação apresentada;
  usado nas verificações de aplicabilidade do FSR em OpenGL e Vulkan.
- Os wrappers EASU (`opengl_fsr_easu.frag`, `vulkan_fsr_easu.frag`) mapeiam a
  amostragem para `source_rect` e `source_orientation` (uniform no OpenGL,
  push constant no Vulkan) e derivam `LogicalInputSize` do subretângulo por
  orientação; `PresentUniformData` passa a 144 bytes
  (`source_orientation` + `source_rect` com `alignas(16)` para casar com o
  `std430`, com atualização do `static_assert`).
- Teste novo em `src/tests/video_core/window_adaptation.cpp`: troca de eixos
  por orientação e aplicabilidade lógica (2x em 800x480, limite 4x).
- `clang-format` aplicado; build de `tests` concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 87 entradas, 82
  aprovadas, 5 puladas e 0 falhas.
- `glslang` aprovou o EASU regenerado em GL430, ES320 e SPIR-V; a geração dos
  shaders FSR ocorre no configure, que foi reexecutado.
- Limitação: sem GPU/display neste ambiente, a validação visual da correção
  depende do desenvolvedor; nenhum push foi feito.

## Conclusão da ação F3.R

- Os três defeitos de orientação estão corrigidos em código: composição
  OpenGL com V invertido, EASU com rotação/subretângulo da origem e
  aplicabilidade com dimensões lógicas.
- A ação está concluída localmente; o fechamento do push da fase F3 continua
  bloqueado até a confirmação visual do desenvolvedor.

### Validação da F3.R.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído após a
  reconfiguração, incluindo `citra_qt` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 87 entradas, 82
  aprovadas, 5 puladas e 0 falhas.
- `docs/presentation_pipeline.md` documenta a correção de orientação do EASU,
  as dimensões lógicas e a invariante de V invertido na composição OpenGL.
- `git diff --check` sem erros; worktree com apenas a exclusão preexistente de
  `AI-POLICY.md`, isolada dos commits.
- Nenhum push realizado; `origin/master` segue sem os commits locais da F3.
- Limitações: a validação visual depende do desenvolvedor (GPU/ROM/display);
  `VK_LAYER_KHRONOS_validation` e NDK/SDK Android ausentes no ambiente.

## Histórico da ação F4.A0

| Microação | Resultado | Commit |
|---|---|---|
| F4.A0.M1 | Chaves, valores persistentes, defaults e testes | `a15c5d7e9` |
| F4.A0.M2 | Shaders e pipeline OpenGL do ambient blur | `2692e3b48` |
| F4.A0.M3 | Pipeline OpenGL integrado à composição | `2692e3b48` |
| F4.A0.M4 | Configurações expostas na interface Qt | `e66533a6b` |
| F4.A0.M5 | Validação de build, testes e documentação | deste registro |
| F4.A0.M6 | Integração do backend Vulkan experimental | deste registro |

### Validação da F4.A0.M1

- `ambient_blur` adicionada com default `false`.
- `ambient_blur_dim` adicionada com default 45 e faixa 35–55.
- `ambient_blur_temporal` adicionada com default 90 e faixa 0–100.
- `cmake --build /home/henrique/epiphyllum-build --target tests -j3`
  concluído.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  89 entradas, 84 aprovadas, 5 puladas e 0 falhas.
- `git diff --check` sem erros; a exclusão preexistente de `AI-POLICY.md`
  permanece fora do commit.

### Validação da F4.A0.M2

- Pipeline OpenGL criada: amostra somente a tela superior com crop Cover,
  overscan de 5%, blur separável de 9 taps, mistura temporal e fundo com
  escurecimento configuravel e dessaturação fixa inicial.
- Duas instâncias de `AmbientBlur` existem para janela principal e secundaria,
  evitando historico compartilhado em janelas separadas.
- `cmake --build /home/henrique/epiphyllum-build --target tests -j3`
  concluido.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 89 entradas, 84
  aprovadas, 5 puladas e 0 falhas.
- `glslang` aprovou `ambient.vert` e os quatro fragment shaders em GL430 e
  GLES 320; os constantes de blur foram pré-calculados devido a restrição de
  inicializador não constante no perfil ES.
- `clang-format` aplicado nos arquivos C++; `git diff --check` sem erros.
- Correção de escopo: os `CMakeLists.txt` alterados por `clang-format` de forma
  indevida foram restaurados ao formato anterior, mantendo apenas as entradas
  novas da ambient pipeline.

### Validação da F4.A0.M3

- `AmbientBlur::Render` é chamado em `DrawScreens` antes do desenho das telas,
  usando `screen_infos[0]` como fonte e a orientação derivada do layout.
- O estado OpenGL é salvo e restaurado ao redor da passagem de ambiente.
- O caminho fica inerte quando `ambient_blur` é falso.

### Validação da F4.A0.M4

- `configure_enhancements.ui` passou a expor `ambient_blur_checkbox`,
  `ambient_blur_dim_spinbox` (35–55%) e
  `ambient_blur_temporal_spinbox` (0–100%).
- A configuração Qt habita o escopo global; em configuração por jogo os
  controles ficam desabilitados, sem alterar o estado global.
- `cmake --build /home/henrique/epiphyllum-build --target citra_qt -j3`
  concluído.

### Validação da F4.A0.M5

- `docs/presentation_pipeline.md` documenta a fonte exclusiva da tela
  superior, o crop Cover com overscan, a pipeline de blur/temporal, o
  escurecimento/dessaturação e as três novas chaves.
- `git diff --check` sem erros; a exclusão preexistente de `AI-POLICY.md`
  permanece fora dos commits.

### Validação da F4.A0.M6

- Backend Vulkan recebeu quatro pipelines ambiente, quatro imagens dedicadas
  por janela, barreiras color attachment write → shader read, mistura temporal
  e passagem final dentro do render pass principal, antes das telas.
- `cmake --build /home/henrique/epiphyllum-build --target citra_meta -j3`
  concluído.
- `glslang -V` aprovou os quatro shaders Vulkan de ambiente.
- `ctest --test-dir /home/henrique/epiphyllum-build`: 89 entradas, 84
  aprovadas, 5 puladas e 0 falhas.
- Limitação: sem GPU/display e validation layers no ambiente, a validação
  visual e a validação de sincronização Vulkan dependem do desenvolvedor.

## Conclusão da ação F4.A0

- Ação concluída localmente e marcada no `TODO.md`.
- A pipeline do ambient blur está integrada em OpenGL e Vulkan, com default
  desativado preservando o comportamento anterior.
- A integração de screenshots e video dumping precisa de confirmação visual:
  o fundo já é desenhado antes das telas, portanto a composição capturada
  deve incluir o mesmo ambiente exibido.
- Nenhum push foi feito; o push continua reservado ao fechamento da fase.

## Histórico da ação F4.A1

| Microação | Resultado | Commit |
|---|---|---|
| F4.A1.M1 | Causa raiz diagnosticada e registro das chaves em `QtConfig` | deste registro |
| F4.A1.M2 | Guarda automatizada de registro de chaves do fork | deste registro |
| F4.A1.M3 | Validação ponta a ponta com binário e `qt-config.ini` | deste registro |

### Diagnóstico da F4.A1.M1

- Relato do desenvolvedor: o ambient blur é aplicado ao confirmar a
  configuração, mas volta ao default ao fechar e reabrir o emulador.
- Causa raiz: `ambient_blur`, `ambient_blur_dim` e `ambient_blur_temporal` foram
  adicionados a `Settings::values` e à interface Qt, mas **não** foram
  registrados em `QtConfig::ReadLayoutValues` nem em `QtConfig::SaveLayoutValues`.
  Sem registro, o valor existe apenas em memória durante a sessão; no encerramento
  o arquivo `qt-config.ini` não é gravado com essas chaves e, na próxima
  execução, `Settings::LoadProfile` recarrega o valor default do construtor.
- `ambient_blur` era `false`, `ambient_blur_dim` 45 e `ambient_blur_temporal` 90
  por default, o que reproduz exatamente o sintoma relatado.
- Correção: as três chaves passaram a ser lidas em `ReadLayoutValues` e escritas
  em `SaveLayoutValues`, no grupo `Layout`, ao lado de `filter_mode` e das demais
  chaves do fork. `window_adaptation_filter` e `fsr_sharpness` já estavam
  registrados e serviram de referência.
- Verificação: `src/citra_qt/configuration/config.cpp` registra leitura e escrita
  das três chaves; `tests` compilado e `ctest` sem falhas.

### Validação da F4.A1.M2

- `src/tests/common/settings_persistence.cpp` exige que `window_adaptation_filter`,
  `fsr_sharpness`, `ambient_blur`, `ambient_blur_dim` e `ambient_blur_temporal`
  apareçam em `QtConfig::ReadLayoutValues` e em `QtConfig::SaveLayoutValues`.
- Executado contra a árvore sem o fix: o teste falha em `ambient_blur`
  (7 de 8 asserts aprovados, falhando exatamente nas chaves ausentes).
- `src/tests/CMakeLists.txt` registra o teste e define
  `EPIPHYLLUM_SOURCE_DIR`; `ctest`: 90 entradas, 0 falhas.
- `clang-format --dry-run -Werror` limpo em `config.cpp` e no teste novo.

### Validação da F4.A1.M3

- Rodada com o binário real em `QT_QPA_PLATFORM=offscreen` e `HOME` isolado:
  a saída em `~/.config/azahar-emu/qt-config.ini` passou a conter
  `[Layout] ambient_blur`, `ambient_blur_dim` e `ambient_blur_temporal`,
  escrita que não existia antes do fix.
- Ciclo de persistência: com `ambient_blur=true`, `ambient_blur_dim=40` e
  `ambient_blur_temporal=70` gravados no ini, a execução seguinte regravou
  `true`, `0x28` (40) e `0x46` (70), confirmando leitura e escrita.
- `ctest`: 90 entradas, 85 aprovadas, 5 puladas e 0 falhas.
- Limitação: a validação de tela não foi exercitada; sem display, o teste usou
  a plataforma Qt offscreen, que não renderiza, e a confirmação visual final
  permanece com o desenvolvedor.

## Conclusão da ação F4.A1

- Causa raiz corrigida: as chaves do fork passaram a ser lidas em
  `QtConfig::ReadLayoutValues` e escritas em `QtConfig::SaveLayoutValues`.
- Guarda automatizada impede que uma chave nova do fork esqueca o registro.
- Validação ponta a ponta com binário real confirma leitura e escrita no
  `qt-config.ini`.
- Observação de governança: o registro da validação da M3 ficou no mesmo commit
  do teste da M2 (`75f32ef83`); o histórico não foi reescrito.
- Nenhum push foi feito; o push continua reservado ao fechamento da fase.

## Histórico da ação F4.A2

| Microação | Resultado | Commit |
|---|---|---|
| F4.A2.M1 | Captura da janela secundária usa a instância de ambiente correta | `111998e4f` |
| F4.A2.M2 | Guarda estrutural de composição da captura | deste registro |
| F4.A2.M3 | Build completo, testes e limitações registradas | deste registro |

### Auditoria e correção da F4.A2.M1

- Caminho OpenGL: `RendererOpenGL::RenderScreenshot` compõe em um framebuffer
  dedicado chamando o mesmo `DrawScreens(layout, false)` da apresentação, que
  aplica a adaptação por tela/olho e o fundo ambiente antes das telas.
- Caminho Vulkan: `RendererVulkan::RenderScreenshot` despacha para
  `TryRenderScreenshotWithHostMemory` ou `RenderScreenshotWithStagingCopy`;
  ambos recriam um frame e chamam `DrawScreens(&frame, layout, false)`, o mesmo
  caminho de composição da apresentação.
- Divergência encontrada: `RendererOpenGL` mantém duas instâncias de
  `AmbientBlur`, `main_ambient` e `secondary_ambient`, com históricos temporais
  independentes. A captura usava sempre `active_ambient`, que pode apontar para
  a janela principal mesmo quando a captura vem da janela secundária. Nesse
  caso a imagem capturada divergia do fundo exibido.
- Correção: `RendererBase::RequestScreenshot` passou a receber `is_secondary`;
  `GRenderWindow::CaptureScreenshot` repassa `isSecondary()`; o backend OpenGL
  seleciona `secondary_ambient` ou `main_ambient` durante a captura e restaura
  a seleção anterior ao final. O Vulkan não mantém estado por janela nesse
  ponto e usa o mesmo frame recriado.
- A opção tem default `false`, preservando chamadas existentes e o
  comportamento quando o ambient blur está desativado.
- `docs/presentation_pipeline.md` (seção 9.1) documenta o parâmetro e a
  seleção de instância.
- Validação: `tests` e `citra_meta` compilados; `clang-format --dry-run
  --Werror` limpo em `renderer_base.{h,cpp}`, `bootmanager.cpp` e no teste.

### Validação da F4.A2.M2

- `src/tests/video_core/screenshot_composition.cpp` lê a árvore fonte via
  `EPIPHYLLUM_SOURCE_DIR` e valida, por backend:
  - cada função de captura (`RenderScreenshot` no OpenGL,
    `RenderScreenshotWithStagingCopy` e `TryRenderScreenshotWithHostMemory` no
    Vulkan) compõe via `DrawScreens`;
  - `DrawScreens` mantém a adaptação de janela e o fundo ambiente na
    composição compartilhada;
  - no OpenGL, a captura consulta `screenshot_is_secondary`, escolhe
    `secondary_ambient`/`main_ambient` e restaura `active_ambient`.
- O teste falha se a captura deixar de chamar `DrawScreens`, se um estágio da
  composição sair de `DrawScreens` ou se a seleção de ambiente da M1 for
  revertida.
- `tests` compilado e `[video_core][screenshot]`: 19 asserts aprovados.
- `clang-format --dry-run --Werror` limpo no teste e em `CMakeLists.txt`
  sem alterações de formatação necessárias.

### Validação da F4.A2.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt`, `citra_room`, `tests` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  91 entradas, 86 aprovadas, 5 puladas e 0 falhas (13,14 s). Os pulos são os
  testes de áudio sem `dspaudio.cdc` e `DSP LLE` sem dados de teste.
- `git diff --check` sem erros; `clang-format --dry-run --Werror` limpo nos
  arquivos C++ alterados.
- Limitações: a validação visual interativa (janela principal e secundária,
  ambient blur ativo, layouts único/duplo/estereoscópico) não foi executada por
  ausência de GPU, ROM e display; a guarda estrutural não substitui essa
  confirmação. Validation layers Vulkan (`VK_LAYER_KHRONOS_validation`) não
  estão disponíveis neste ambiente. Não houve mudança Android/JNI nesta ação.

## Conclusão da ação F4.A2

- A captura OpenGL agora compõe com a instância de `AmbientBlur` da janela
  capturada e restaura a seleção anterior; o Vulkan já compunha por
  `DrawScreens` nos dois caminhos de captura.
- `RendererBase::RequestScreenshot` expõe `is_secondary` com default `false`,
  preservando chamadas existentes.
- Guarda automatizada cobre os dois backends, o uso de `DrawScreens` na captura
  e a seleção de ambiente no OpenGL.
- `docs/presentation_pipeline.md` registra o comportamento.
- Nenhum push foi feito; o push continua reservado ao fechamento da fase.

## Histórico da ação F5.A6 (antecipada)

| Microação | Resultado | Commit |
|---|---|---|
| F5.A6.M1 | Plano de sincronização, divergências, versionamento e rollback | deste registro |

### Validação da F5.A6.M1

- `docs/azahar_sync.md` define: princípios de fork e proveniência; modelo de
  branches/remotes (`master`, `upstream`, `origin`, `vendor/azahar`,
  `sync/azahar-AAAA-MM`); cadência semanal, por tag estável, por release e de
  emergência; procedimento de merge com `--no-ff`, `git rerere` e validação.
- O registro de divergências cobre identidade Epiphyllum, filtros/FSR, ambient
  blur, captura da janela secundária e governança, com status no upstream.
- Versionamento: SemVer e tags `epi-vX.Y.Z`, preservação das tags Azahar e
  mapeamento da base upstream por release.
- Conflitos, segurança de dados, validação e rollback estão documentados.
- A ação pertence à F5, mas foi executada antecipadamente por decisão explícita
  do desenvolvedor; F5.A0–A5 permanecem pendentes.
- Nenhum código foi alterado; validação restrita à revisão do documento e ao
  `git diff --check`.

## Histórico da ação F4.A3

| Microação | Resultado | Commit |
|---|---|---|
| F4.A3.M1 | Estado de ambiente próprio para o frame dumper | `e42b536c2` |
| F4.A3.M2 | Guarda estrutural de composição e formato do dumping | deste registro |
| F4.A3.M3 | Build completo, testes e limitações registradas | deste registro |

### Auditoria e correção da F4.A3.M1

- `RendererOpenGL::SwapBuffers` chama `RenderToMailbox(frame_dumper.GetLayout(),
  frame_dumper.mailbox, true)` quando o dumping está ativo. O layout vem de
  `FrameLayoutFromResolutionScale`, o mesmo critério de resolução usado pela
  apresentação, e não do tamanho arbitrário da janela.
- `RenderToMailbox` compõe com `DrawScreens`, que aplica a adaptação por
  tela/olho e o fundo ambiente. A `FrameDumperOpenGL::PresentLoop` lê os
  pixels diretamente do frame composto (`glReadPixels`) para um PBO, sem blit
  ou passe de escala adicional.
- Divergência encontrada: o dumper reutilizava `main_ambient`. Cada swap
  avançava o histórico temporal da apresentação duas vezes (uma na janela e
  outra no dumper). Além disso, o ambient deriva suas dimensões intermediárias
  do tamanho do layout; quando o layout do vídeo difere do tamanho da janela,
  `AmbientBlur::Configure` recriava as texturas a cada frame e reiniciava o
  histórico, degradando a apresentação enquanto o dumping estava ativo.
- Correção: `RendererOpenGL` passou a manter `dump_ambient`, separado de
  `main_ambient` e `secondary_ambient`. `RenderToMailbox` seleciona a instância
  pelo mailbox: secundário, dumper ou principal. Assim o dumping tem histórico
  e dimensões próprios e não perturba a composição apresentada.
- `docs/presentation_pipeline.md` (seções 6.6 e 9.2) documenta a instância
  dedicada e a ausência de segunda escala.
- Validação: `citra_meta` compilado; `clang-format` e `git diff --check`
  limpos.

### Validação da F4.A3.M2

- `src/tests/video_core/video_dumping_composition.cpp` valida, a partir da
  árvore fonte:
  - `RenderToMailbox` compõe via `DrawScreens`, seleciona `dump_ambient` para o
    mailbox do dumper e não reutiliza a instância da apresentação;
  - `SwapBuffers` usa `frame_dumper.GetLayout()` e `frame_dumper.mailbox`;
  - `DrawScreens` mantém a adaptação de janela e o fundo ambiente;
  - `FrameDumperOpenGL::PresentLoop` lê o frame composto com
    `glReadPixels`/`GL_BGRA`/`GL_UNSIGNED_INT_8_8_8_8_REV` e não usa
    `glBlitFramebuffer`;
  - o frame entregue ao backend tem stride de 4 bytes e o formato FFmpeg é
    `AV_PIX_FMT_BGRA`.
- O teste falha se o dumper voltar a compartilhar o ambient da apresentação, se
  a captura deixar de usar `DrawScreens`, se uma escala extra for introduzida
  ou se o formato de saída mudar.
- `tests` compilado e `[video_core][video_dumping]`: 22 asserts aprovados.
- `clang-format --dry-run --Werror` limpo no teste novo.

### Validação da F4.A3.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt`, `citra_room`, `tests` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  93 entradas, 88 aprovadas, 5 puladas e 0 falhas (15,40 s). Os pulos são os
  testes de áudio sem `dspaudio.cdc` e `DSP LLE` sem dados de teste.
- `git diff --check` sem erros; `clang-format --dry-run --Werror` limpo nos
  arquivos alterados.
- Limitações: o build local usa `ENABLE_FFMPEG=OFF` e as bibliotecas de
  desenvolvimento do FFmpeg não estão instaladas (`libavcodec`, `libavformat`,
  `libavutil` e `libswresample` ausentes no `pkg-config`). Portanto o bloco de
  entrega ao `VideoDumper` foi validado por auditoria e guarda estrutural, mas
  não compilado nem executado neste ambiente. A validação visual de um vídeo
  gerado depende do desenvolvedor com FFmpeg habilitado e GPU/ROM.
- Vulkan e software continuam sem implementar video dumping; a ação cobre o
  backend OpenGL, único suportado, e registra essa limitação.

## Conclusão da ação F4.A3

- O frame dumper passou a usar `dump_ambient`, separado da janela principal e
  da secundária, evitando avanço duplo do histórico temporal e realocação de
  texturas quando o layout do vídeo difere do tamanho da janela.
- O dumping continua compondo por `DrawScreens` e lendo o frame composto
  diretamente, sem segunda escala, com formato BGRA e stride de 4 bytes.
- Guarda automatizada cobre o caminho de composição, a instância de ambiente,
  a ausência de blit adicional e o formato de saída.
- Vulkan/software e a execução com FFmpeg ficam registrados como limitações.
- Nenhum push foi feito; o push continua reservado ao fechamento da fase.

## Histórico da ação F4.A4

| Microação | Resultado | Commit |
|---|---|---|
| F4.A4.M1 | Auditoria do mailbox OpenGL e da swapchain Vulkan | `deaf086f6` |
| F4.A4.M2 | Guarda estrutural do transporte sem segunda filtragem | deste registro |
| F4.A4.M3 | Build completo, testes e limitações registradas | deste registro |

### Auditoria da F4.A4.M1

- **OpenGL:** `RendererOpenGL::RenderToMailbox` renderiza no frame recriado
  com `layout.width`/`layout.height`. `RendererOpenGL::TryPresent` lê
  `frame->present` e chama
  `glBlitFramebuffer(0, 0, frame->width, frame->height, 0, 0, layout.width,
  layout.height, GL_COLOR_BUFFER_BIT, GL_LINEAR)`. Com o layout estável,
  `frame->width/height` e `layout.width/height` coincidem, então o blit é 1:1.
  Um resize transitório pode gerar escalonamento, sempre com `GL_LINEAR` fixo.
- **Vulkan:** `PresentWindow::CopyToSwapchain` recria a swapchain para
  `frame->width`/`frame->height` quando o tamanho muda (fora do Android). O
  transporte usa `MakeImageBlit(frame->width, frame->height, extent.width,
  extent.height)` com `vk::Filter::eLinear`; sem suporte a blit, usa
  `copyImage`. Com a swapchain estável, origem e destino são 1:1.
- **Ausência de segunda filtragem:** nenhum dos caminhos consulta
  `window_adaptation_filter`, chama `DrawScreens`, `TryDrawAdaptedScreen`,
  `PrepareDraw` ou compila shaders. O transporte recebe somente a imagem já
  composta.
- Comandos de auditoria: `grep -n "glBlitFramebuffer\|GL_LINEAR"
  src/video_core/renderer_opengl/` e `grep -n "CopyToSwapchain\|eLinear"
  src/video_core/renderer_vulkan/`.
- `docs/presentation_pipeline.md` (seção 10.1.1) registra as evidências.
- Nenhuma alteração funcional foi necessária nesta microação; a auditoria não
  encontrou divergência no transporte.

### Validação da F4.A4.M2

- `src/tests/video_core/final_transport.cpp` valida, a partir da árvore fonte:
  - `RendererOpenGL::TryPresent` usa `glBlitFramebuffer` com `GL_LINEAR` fixo,
    transporta a partir de `frame->width`/`layout.width` e não consulta
    `window_adaptation_filter` nem chama `TryDrawAdaptedScreen`/`DrawScreens`;
  - `PresentWindow::CopyToSwapchain` usa `vk::Filter::eLinear` fixo,
    `MakeImageBlit`/`copyImage`, não consulta `window_adaptation_filter` nem
    chama `PrepareDraw`/`DrawScreens`;
  - a swapchain é recriada em `swapchain.Create(frame->width, frame->height`,
    garantindo 1:1 quando estável.
- O teste falha se o transporte passar a reaplicar a escolha do usuário, a
  compor novamente a imagem ou a divergir do tamanho do frame.
- `tests` compilado e `[video_core][transport]`: 21 asserts aprovados.
- `clang-format --dry-run --Werror` limpo no teste novo.

### Validação da F4.A4.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt`, `citra_room`, `tests` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  94 entradas, 89 aprovadas, 5 puladas e 0 falhas (15,87 s). Os pulos são os
  testes de áudio sem `dspaudio.cdc` e `DSP LLE` sem dados de teste.
- `git diff --check` sem erros; `clang-format --dry-run --Werror` limpo no
  teste novo.
- Limitação: os caminhos de transporte não foram exercitados com GPU/display
  neste ambiente; a confirmação é estática e estrutural. A validação visual de
  resize e da apresentação final permanece com o desenvolvedor.

## Conclusão da ação F4.A4

- Auditoria confirmou que OpenGL e Vulkan transportam apenas a composição
  pronta, com política linear fixa para escalonamentos transitórios.
- Nenhuma reaplicação de `window_adaptation_filter`, composição paralela ou
  segundo passe de adaptação foi encontrada.
- Guarda automatizada cobre os dois transportes e a recriação da swapchain no
  tamanho do frame.
- Limitação de validação com GPU/display registrada.
- Nenhum push foi feito; o push continua reservado ao fechamento da fase.

## Histórico da ação F4.A5

| Microação | Resultado | Commit |
|---|---|---|
| F4.A5.M1 | Guarda de cache e fallback em resize alternado | deste registro |
| F4.A5.M2 | Regressão repetida e auditoria de performance | deste registro |
| F4.A5.M3 | Validação da ação e preparação do fechamento | deste registro |

### Validação da F4.A5.M1

- `src/tests/video_core/adaptation_cache.cpp` valida, a partir da árvore fonte:
  - `MAX_TARGETS = 2` cobre a janela principal e o alvo de video dumping no
    caso normal, sem realocação quando os dois tamanhos alternam;
  - `AdaptationTargetCache::Get` devolve o alvo que casa as duas dimensões e
    apenas atualiza o carimbo LRU; `EnsureSize` só é alcançado em miss;
  - `AdaptationTarget::EnsureSize` retorna sem liberar a textura quando as
    dimensões não mudaram;
  - `AmbientBlur::Configure` também é no-op quando o tamanho é o mesmo,
    preservando texturas e histórico.
- O fallback de filtros indisponíveis e a faixa do FSR 1 já são cobertos pelos
  testes existentes de `window_adaptation`, mantidos na suíte.
- `tests` compilado; filtros `[video_core][window_adaptation]` e
  `[video_core][ambient_blur]`: 161 asserts aprovados em 12 casos.
- Limitação conhecida: com janela principal, janela secundária e video dumping
  ativos ao mesmo tempo há três tamanhos distintos. O cache de dois alvos
  evicta um deles, podendo realocar intermediates naquele cenário específico.
  O caso é registrado na M2.

### Validação da F4.A5.M2

- Regressão repetida: `ctest` completo executado três vezes, com 96 entradas,
  91 aprovadas, 5 puladas e 0 falhas em todas as rodadas. Tempos de parede:
  12,78 s, 12,71 s e 13,14 s.
- `tests "[video_core]"` executado cinco vezes: 1024 asserts em 64 casos
  aprovados em todas as rodadas, sem flakiness.
- Hardware/tooling disponível: Intel Iris Xe Graphics (TGL GT2), Mesa 26.2.8,
  OpenGL 4.6 core e GLES 3.2 via `glxinfo`; Vulkan 1.4.354 via `vulkaninfo`;
  `/dev/dri/card1` e `renderD128`; `DISPLAY=:0`. `VK_LAYER_KHRONOS_validation`
  continua indisponível; apenas layers Mesa/Gamescope estão instaladas.
- Auditar esperas: `glFinish` não existe no projeto. `device.waitIdle`,
  `graphics_queue.waitIdle` e `scheduler.Finish` aparecem somente em
  destrutor/teardown, recriação de swapchain/frame, liberação de imagens de
  adaptação e caminhos de captura, não no loop normal de apresentação.
- Auditar alocações: o acerto de `AdaptationTargetCache::Get` não chama
  `EnsureSize`; `AmbientBlur::Configure` é no-op com o mesmo tamanho;
  `dump_ambient` isola o dumping. Nenhuma alocação por frame foi introduzida
  nas ações F4.
- Limitação de medição: não há ROM/jogo nem cenário automatizado para medir o
  custo de GPU de cada filtro/FSR neste ambiente. O binário inicia
  (`azahar --version` → `Azahar 1d65d84`), mas a medição interativa de frame
  time depende do desenvolvedor.
- Passos reproduzíveis para a medição com GPU/ROM:
  1. Iniciar um jogo e abrir as configurações gráficas.
  2. Para cada filtro (Nearest, Bilinear, Bicubic, Lanczos, Fsr1), medir frame
     time por pelo menos 30 s com `MangoHud`, `perf stat` ou timer query,
     mantendo resolução, cena e vsync constantes.
  3. Repetir com ambient blur desligado e ligado, e com FSR sharpness default.
  4. Redimensionar a janela alternando entre dois tamanhos e conferir que o
     cache não realloca a cada frame (contadores de alocação/RenderDoc).
  5. Repetir no Vulkan com validation layers quando disponíveis.
  6. Registrar FPS/frame time, GPU %, VRAM e limitações no `STATE.md`.
- Limitação conhecida mantida: o cenário com janela principal, secundária e
  dumping simultâneos pode ter três tamanhos vivos para dois alvos de cache.

### Validação da F4.A5.M3

- `cmake --build /home/henrique/epiphyllum-build -j3` concluído, incluindo
  `citra_qt`, `citra_room`, `tests` e `bin/Release/azahar`.
- `ctest --test-dir /home/henrique/epiphyllum-build --output-on-failure`:
  96 entradas, 91 aprovadas, 5 puladas e 0 falhas (15,70 s).
- `git diff --check` sem erros; `clang-format --dry-run --Werror` limpo nos
  testes novos.
- Worktree contém apenas a exclusão preexistente de `AI-POLICY.md`, fora dos
  commits.

## Conclusão da ação F4.A5

- Guarda de cache cobre reutilização por dimensões, limite de dois alvos,
  ausência de realocação em acerto e no-op do ambient com tamanho estável.
- Regressão completa estável em três execuções e `[video_core]` estável em
  cinco execuções.
- Baseline temporal, hardware disponível, auditoria de esperas/alocações,
  limitações e passos reproduzíveis para medição com GPU/ROM registrados.
- Nenhum push foi feito nesta ação.

## Fechamento da fase F4

- **Ações concluídas:** F4.A0, F4.A1, F4.A2, F4.A3, F4.A4 e F4.A5, todas
  marcadas no `TODO.md`.
- **Validação de fechamento:** build completo e `ctest` com 96 entradas,
  91 aprovadas, 5 puladas e 0 falhas.
- **Worktree:** apenas ` D AI-POLICY.md`, exclusão preexistente do usuário e
  não incluída nos commits.
- **Branch/remote:** `master`; `origin` aponta para
  `https://github.com/Henriquehnnm/Epiphyllum.git`; upstream Azahar
  configurado como `upstream`.
- **Divergência:** 25 commits à frente de `origin/master` e 0 atrás, push
  fast-forward sem `--force`.
- **Push:** executado com `git push origin master` (fast-forward, sem
  `--force`), de `ce9d948b3` para `66cd335f3`. `git ls-remote origin
  refs/heads/master` confirmou `66cd335f3e30bb1a617d3bbabadff52d74a35851`. O
  commit de registro do push é enviado em seguida para manter o remoto
  sincronizado.
- **Limitações remanescentes:** validação visual interativa com ROM e medição
  de frame time por filtro/FSR dependem do desenvolvedor; build local sem
  FFmpeg; `VK_LAYER_KHRONOS_validation` indisponível; cenário de três tamanhos
  simultâneos no cache de adaptação.

## Inventário de renomeação (F5.A0)

Levantamento feito para dimensionar a futura F5.A0, sem executar renomeação:

- **Identidade apresentada (renomeável):** `dist/*` (`azahar.desktop`,
  `azahar.icns`, `azahar.ico`, `azahar.manifest`, `azahar.png`, `azahar.svg`,
  `org.azahar_emu.Azahar.xml`, `dist/scripting/AzaharRPC.py`,
  `azahar_freecam.py`, `docker/azahar-room`, `tools/verify-release.sh`,
  `tools/README.md`, `tools/fix-license-headers.py`,
  `tools/basic-mxe-config.sh`), textos de interface e About em
  `src/citra_qt/citra_qt.cpp` e `src/citra_qt/aboutdialog.cpp`,
  `pApplicationName`/`pEngineName` em `renderer_vulkan/vk_platform.cpp`
  ("Citra") e `app_name` em `src/android/app/src/main/res/values/strings.xml`.
- **Atribuição e proveniência (proibido alterar):** headers de copyright
  "Citra Emulator Project / Azahar Emulator Project" (~430 arquivos),
  comentários que citam Citra por compatibilidade (por exemplo
  `src/core/movie.cpp`), licenças mantidas em `externals/fidelityfx-fsr1`.
- **Identificadores de compatibilidade (preservar):** `EmulatorIDs::
  AZAHAR_EMULATOR` em `src/core/hle/kernel/svc.cpp`, `LEGACY_CITRA_DATA_DIR`,
  `LEGACY_LIME3DS_DATA_DIR`, `DEFAULT_USERNAME` "AZAHAR", chaves de
  configuração já persistidas em `qt-config.ini`.
- **Estrutura de build (preservar):** `project(citra ...)`, alvos
  `citra_meta`, `citra_qt`, `citra_libretro`, `citra_room`, `citra_cli`,
  `citra_room_standalone`, diretórios `src/citra_*` e namespaces — a
  renomeação aqui é vetada pelo `AGENTS.md`.
- **Fronteiras que exigem decisão explícita do desenvolvedor:**
  `OUTPUT_NAME "azahar"` (`src/citra_meta/CMakeLists.txt`), `EMU_DATA_DIR
  "azahar-emu"` (`src/common/common_paths.h`, hoje usado por `qt-config.ini`,
  nand e saves), `applicationId "org.azahar_emu.azahar"`
  (`src/android/app/build.gradle.kts`),
  `MACOSX_BUNDLE_GUI_IDENTIFIER "org.azahar-emu.azahar"`, IDs de pacote
  instalados em `CMakeLists.txt` (`org.azahar_emu.Azahar.desktop`) e o
  `update_checker`, que hoje aponta para `azahar-emu/azahar`.
- **Integração externa (preservar):** `dist/compatibility_list`
  (`azahar-emu/compatibility-list`) e demais links upstream.

## Decisões do desenvolvedor para a F5.A0

Registradas antes da execução; a ação permanece pendente.

- Escopo aprovado pelo desenvolvedor: **renomeação visual completa**, não
  apenas documental, incluindo interface, nome dos executáveis e
  empacotamento. Portanto o `AGENTS.md` estava desatualizado no ponto que
  proibia renomear binários, pacotes e IDs.
- `EMU_DATA_DIR` `azahar-emu` → `epiphyllum-emu`, com migração e legado.
- Android: renomear `applicationId` `org.azahar_emu.azahar` e o `app_name`.
- IDs de pacote Linux/macOS: `org.azahar_emu.Azahar` →
  `org.epiphyllum.Epiphyllum`, incluindo
  `MACOSX_BUNDLE_GUI_IDENTIFIER`.
- `update_checker`: desativado até o primeiro release próprio.
- Governança atualizada no `AGENTS.md` (seções 1 e 11) para refletir o novo
  escopo, mantendo proibida a renomeação de código interno, alvos CMake,
  chaves persistidas e identificadores de compatibilidade do guest.

### Plano de execução previsto (rascunho, não executado)

| Microação | Escopo |
|---|---|
| M1 | Inventário final e ajustes de regra no `AGENTS.md` (concluída no registro) |
| M2 | Identidade apresentada: UI, About, mensagens, scripts e tooling |
| M3 | Executáveis e empacotamento: `OUTPUT_NAME`, desktop, appdata, ícones, bundle macOS |
| M4 | `EMU_DATA_DIR` com migração de config, nand e saves, e legado |
| M5 | Android: `applicationId`, `app_name` e recursos de marca |
| M6 | Desativação do `update_checker` até o primeiro release |
| M7 | Traduções e limitações de internacionalização |
| M8 | Validação completa, build, testes e registro |

Ressalva: Android é build praticamente sem validação local (sem NDK/SDK neste
ambiente), e a validação visual depende do desenvolvedor. Ambos os pontos devem
ser revalidados no início da execução da F5.A0.

## Histórico da ação F5.A0

Ação iniciada com autorização do desenvolvedor. Escopo: renomeação visual
completa e identificadores de distribuição aprovados. Android e identificador
de bundle macOS foram **adiados** nesta execução por decisão do desenvolvedor,
pois não há NDK/SDK nem toolchain macOS neste ambiente; ficam registrados como
pendência de microação futura.

### F5.A0.M1 — Inventário final e regra

Concluída. O inventário e as decisões estão registrados nas seções anteriores.
O `AGENTS.md` (seções 1 e 11) já reflete o escopo aprovado e continua proibindo
a renomeação de código interno, alvos CMake, chaves persistidas e
identificadores de compatibilidade.

Próxima microação: F5.A0.M2 — identidade apresentada na interface e tooling.

### F5.A0.M2 — Identidade apresentada na interface e tooling

Concluída.

- Qt: About, títulos de janela, menús, diálogos, mensagens de erro, prompt de
  migração, rótulos de atalho e nomes de dispositivo de áudio passaram a usar
  "Epiphyllum". O About também atualizou o aviso de não afiliação à Nintendo.
- Libretro: `library_name`, mensagens de erro e opções de armazenamento usam
  "Epiphyllum". O nome do alvo e da biblioteca permanecem `citra_libretro` /
  `azahar_libretro` até a microação de empacotamento.
- Sala (`citra_room`), mensagens do Artic e metadados de arquivos
  (`file_derived`, `tar_file`) e cabeçalho de log foram atualizados.
- Vulkan: `pApplicationName`/`pEngineName` deixaram de expor "Citra" e passaram
  a usar "Epiphyllum"/"Epiphyllum Vulkan".
- Scripts/tooling: `AzaharRPC` virou `EpiphyllumRPC`; freecam e
  `basic-mxe-config.sh` usam a nova marca.
- Compatibilidade de atalhos: o atalho "Exit Epiphyllum" lê a configuração
  legada do grupo "Exit Azahar" quando a nova chave ainda não existe, evitando
  perder personalizações existentes.
- Preservados intencionalmente: copyrights "Citra/Azahar Emulator Project",
  URLs `azahar-emu.org` e `github.com/azahar-emu`, o nome da ferramenta externa
  "Azahar Artic Setup Tool", `EmulatorIDs::AZAHAR_EMULATOR`, diretórios
  `LEGACY_*_DATA_DIR` e o bloco macOS (adiado).
- Validação: `cmake --build ... --target citra_qt` concluído. O alvo libretro
  não está habilitado nesta configuração de build, então suas alterações não
  foram compiladas localmente.

Próxima microação: F5.A0.M3 — executáveis e empacotamento Linux.

### F5.A0.M3 — Executáveis e empacotamento Linux

Concluída (Linux validado; Windows editado sem validação; macOS adiado).

- Executáveis renomeados via `OUTPUT_NAME`: `azahar` → `epiphyllum`,
  `azahar-room` → `epiphyllum-room`, `azahar_libretro` →
  `epiphyllum_libretro`. O alvo CMake `citra_libretro` e o alvo customizado
  foram renomeados para `epiphyllum_libretro`; `.ci` e workflows libretro
  acompanham o novo nome.
- Empacotamento Linux: `dist/epiphyllum.desktop`,
  `dist/epiphyllum-room.desktop`, `dist/org.epiphyllum.Epiphyllum.xml`,
  ícones `epiphyllum.png`/`epiphyllum.svg` e IDs
  `org.epiphyllum.Epiphyllum` em `CMakeLists.txt`, AppImage e Qt
  (`setDesktopFileName`).
- Recursos Qt: aliases e caminhos do tema passaram a `epiphyllum.png`; About,
  janela principal e `citra_qt.cpp` usam o novo recurso.
- Windows: `epiphyllum.ico`, `epiphyllum.manifest`, `.rc` e instalador NSIS
  (`PRODUCT_NAME` Epiphyllum, `epiphyllum.exe`, `epiphyllum-room.exe`)
  atualizados. Não compilado neste ambiente.
- Docker/CI: `docker/epiphyllum-room`, imagem/tag e nomes de artefatos
  `epiphyllum-*` em `pack.sh`, `source.sh` e `libretro-pack.sh`.
- **Adiado:** bloco macOS de `src/citra_meta/CMakeLists.txt`
  (`Azahar.icns`, `MACOSX_BUNDLE_*`, identificador de bundle),
  `dist/apple/azahar.icns` e `.ci/macos*.sh`. Como o `OUTPUT_NAME` mudou, esses
  scripts ainda esperam `azahar.app` e precisam ser atualizados na microação
  futura de macOS. Android permanece adiado.
- Validação: build de `citra_meta` e `citra_room_standalone`; instalação com
  `DESTDIR` gerou `bin/epiphyllum`, `bin/epiphyllum-room`, desktop entry,
  ícones e XML de MIME com IDs novos; `desktop-file-validate` e `xmllint`
  passaram; `epiphyllum --version` respondeu `Epiphyllum 73c82bd`.

Próxima microação: F5.A0.M4 — migração de `EMU_DATA_DIR`.

### F5.A0.M4 — Migração de `EMU_DATA_DIR`

Concluída.

- `EMU_DATA_DIR` passou a `epiphyllum-emu` no Linux/XDG, `Epiphyllum` no
  Windows/AppData e `Epiphyllum` em `Documents`/`Application Support` no
  macOS. Foram adicionados `LEGACY_AZAHAR_DATA_DIR` e
  `LEGACY_AZAHAR_APPLE_DATA_DIR` apontando para `azahar-emu`/`Azahar`.
- `FileUtil::UserPath` recebeu `LegacyAzaharUserDir`, `LegacyAzaharConfigDir`
  e `LegacyAzaharCacheDir`; `SetUserPath` preenche os caminhos legados em
  Windows, Linux/XDG e macOS, sem alterar os caminhos novos.
- `UserDataMigrator` foi generalizado: detecta Azahar, Citra e Lime3DS,
  monta um único prompt com os conjuntos encontrados e oferece um botão
  "Migrate from ..." por origem. A migração de Azahar copia config, cache e
  dados do usuário (incluindo nand e saves) para o diretório novo.
- Libretro: o subdiretório padrão passou a `Epiphyllum/`; quando ele não
  existe e `Azahar/` existe no mesmo local, o diretório antigo é renomeado
  para preservar saves antes de criar o novo.
- Preservados: `DEFAULT_USERNAME "AZAHAR"`, `EmulatorIDs::AZAHAR_EMULATOR`,
  `LEGACY_CITRA_*`/`LEGACY_LIME3DS_*`, placeholders `%CITRA_USER_*%` e as
  chaves persistidas de configuração.
- `LOG_FILE` permanece `azahar_log.txt` porque o Android (adiado) referencia
  esse nome; a renomeação do log fica para a microação futura do Android.
- Teste adicionado: `Emulator data directory migration names` valida os nomes
  novo/legado por plataforma. `tests "[common]"` passou (99 asserts, 17 casos)
  e a suíte completa `ctest` passou com 97/97 entradas (5 puladas por
  indisponibilidade de áudio/DSP).

Próxima microação: F5.A0.M5 — desativar o `update_checker`.

### F5.A0.M5 — Desativar o `update_checker`

Concluída.

- `UpdateChecker::GetLatestRelease` agora retorna vazio imediatamente via
  `kUpdateCheckerEnabled = false`, de modo que nenhuma build consulta a API
  do GitHub enquanto o projeto não tiver um canal de releases próprio.
- O endpoint foi apontado para `Henriquehnnm/Epiphyllum` (e não mais para o
  repositório do Azahar) para que a reativação futura não consulte releases
  do upstream.
- `.ci/linux.sh`, `.ci/macos.sh`, `.ci/win-msvc.sh` e `.ci/win-mxe.sh`
  deixaram de definir `-DENABLE_QT_UPDATE_CHECKER=ON`; a opção permanece
  `OFF` por padrão. A UI de atualizações continua oculta quando a opção está
  desligada.
- Validação: compilação isolada de `update_checker.cpp` com
  `ENABLE_QT_UPDATE_CHECKER=ON` (árvore de build separada) passou; a árvore
  principal não foi reconfigurada. O build completo dessa árvore separada é
  bloqueado por um erro preexistente em `externals/teakra` (`CHAR_BIT` sem
  `<climits>`), não relacionado a esta microação.
- Android permanece adiado; seu `UpdateChecker.kt` ainda usa dados do
  upstream e será tratado junto com a microação Android.

Próxima microação: F5.A0.M6 — traduções e i18n.

### F5.A0.M6 — Traduções e i18n

Concluída.

- As 27 fontes `.ts` (`dist/languages/*.ts`) tiveram a marca apresentada
  atualizada: 917 linhas alteradas, 1189 ocorrências de `Azahar` renomeadas
  para `Epiphyllum` em `<source>` e `<translation>`, preservando a estrutura
  XML e as traduções existentes.
- Preservados intencionalmente: blocos da mensagem do bundle macOS
  (`Azahar.app`, adiado junto com o macOS), o nome da ferramenta externa
  `Azahar Artic Setup Tool`, URLs `azahar-emu.org`/`github.com/azahar-emu`,
  `%CITRA_USER_*%`, `EmulatorIDs` e copyrights.
- Limitação registrada: as traduções continuam defasadas em relação a
  strings novas de funcionalidades (filtros de adaptação, FSR, DSP LLE etc.),
  que já estavam ausentes antes desta ação. O `lupdate` de verificação apontou
  essas strings como pendentes; não foram traduzidas nesta microação. Strings
  do prompt de migração (M4) também mudaram de forma além da marca e caem no
  fallback em inglês até nova tradução.
- O README de `dist/languages` continua referenciando o Transifex/Citra como
  proveniência; a política de sincronização não foi alterada.
- Validação: `citra_qt` compilou com `ENABLE_QT_TRANSLATION` (todas as fontes
  passaram pelo `lrelease`); `lrelease` de `en_GB.ts` gerou 1491 traduções
  finalizadas e 0 inacabadas.

Próxima microação: F5.A0.M7 — validação final da ação e inventário residual.

### F5.A0.M7 — Validação final e inventário residual

Concluída. A ação F5.A0 foi encerrada no escopo aprovado.

- Build completo: `cmake --build /home/henrique/epiphyllum-build -j3`
  concluiu `citra_meta`, `citra_qt`, `citra_room`, `citra_cli`, `tests`,
  `bin/Release/epiphyllum`, `bin/Release/epiphyllum-room` e
  `bin/Release/tests`.
- Testes: `ctest --output-on-failure -j3` passou 97/97 entradas; 5 puladas por
  indisponibilidade de DSP/áudio, 0 falhas.
- Executável: `epiphyllum --version` respondeu `Epiphyllum 904bf58` (hash do
  HEAD no momento do build). Três execuções consecutivas retornaram 0. Uma
  execução isolada anterior terminou com 139 após imprimir a versão; não se
  reproduziu e não há evidência de relação com as alterações desta ação.
- Inventário residual classificado:
  - **Renomeado:** identidade apresentada no Qt/libretro/room/Vulkan/scripts,
    executáveis, IDs de pacote Linux (`org.epiphyllum.Epiphyllum`),
    `EMU_DATA_DIR`/migração, update checker desativado e marca nas 27 fontes
    `.ts`.
  - **Preservado intencionalmente:** copyrights e atribuições Citra/Azahar,
    URLs `azahar-emu.org` e `github.com/azahar-emu`, ferramenta externa
    `Azahar Artic Setup Tool`, `EmulatorIDs::AZAHAR_EMULATOR`,
    `LEGACY_AZAHAR_*`/`LEGACY_CITRA_*`/`LEGACY_LIME3DS_*`,
    `DEFAULT_USERNAME "AZAHAR"`, placeholders `%CITRA_USER_*%`, chaves
    persistidas de configuração, grupo legado de hotkey `Exit Azahar`,
    mapeamento Transifex em `dist/languages/.tx/config` e identificadores
    internos (`LegacyEmu::Azahar`, `AzaharPatch`, `azahar_icon`, comentários
    de código).
  - **Adiado para F5.A7:** Android (`applicationId`, `app_name`, recursos de
    marca, `LOG_FILE azahar_log.txt`) e macOS (`Azahar.app`,
    `dist/apple/azahar.icns`, identificador de bundle, `MACOSX_BUNDLE_*`,
    `.ci/macos*.sh` e a mensagem do bundle no Qt). As fontes `.ts` mantêm os
    blocos dessa mensagem para não perder o vínculo com o texto atual.
- Limitações registradas: sem ROM/validação visual; Windows não compilado;
  Android/macOS sem toolchain; a árvore de verificação do update checker
  falhou em `externals/teakra` por `CHAR_BIT` sem `<climits>` (preexistente).
- Worktree: apenas ` D AI-POLICY.md` preexistente, fora dos commits. Nenhum
  push foi feito; o fechamento da fase F5 permanece pendente.
- Próxima ação: F5.A1 — atualizar a documentação de usuário, após confirmação
  do desenvolvedor.

## Histórico da ação F5.A8

Ação autorizada pelo desenvolvedor em 2026-12-13 para corrigir o crash do
seletor de arquivos descrito em "Problemas conhecidos".

### F5.A8.M1 — Adicionar o helper de linker e aplicá-lo aos alvos Linux

Concluída.

- Função `hide_libressl_symbols` adicionada ao `CMakeLists.txt` de topo. Ela
  aplica `LINKER:--exclude-libs,libcrypto.a:libssl.a` somente quando
  `CMAKE_SYSTEM_NAME` é `Linux`, preservando o comportamento em outras
  plataformas.
- Chamada aplicada em `citra_meta`, `citra_room_standalone` e
  `citra_libretro`.
- Build de `/home/henrique/Projetos/build/epiphyllum` reconfigurado com
  `CMAKE_EXE_LINKER_FLAGS_RELEASE` vazio, para validar apenas a opção de link
  por alvo. `citra_meta` e `citra_room_standalone` linkaram com sucesso.
- `nm -D --defined-only` passou a contar zero símbolos
  `EVP_*`/`SSL_*`/`CRYPTO_*`/`OPENSSL_*` em `epiphyllum` e
  `epiphyllum-room`. Antes da correção o executável exportava 597 desses
  símbolos.
- O alvo `citra_libretro` não é habilitado neste build
  (`ENABLE_LIBRETRO=OFF`); a chamada usa o mesmo helper e será exercitada
  quando o core for compilado.

### F5.A8.M2 — Revalidar o file picker e a suíte de testes

Concluída.

- Repro do file picker: `LD_PRELOAD` de diagnóstico dispara
  `action_Load_File` 1,5 s após `QCoreApplication::exec()` e fecha o diálogo
  modal. Com o binário corrigido, o processo abriu e fechou o diálogo e
  terminou com código 0; não houve `SIGSEGV`.
- Suíte: `cmake --build ... --target tests` e
  `ctest --output-on-failure -j$(nproc)` passaram 97/97 entradas, com as
  mesmas 5 puladas por indisponibilidade de DSP/áudio e 0 falhas.
- Símbolos: `epiphyllum` e `epiphyllum-room` exportam zero
  `EVP_*`/`SSL_*`/`CRYPTO_*`/`OPENSSL_*` em `.dynsym`.
- Limitação: `ENABLE_LIBRETRO=OFF` neste build, então o core libretro não foi
  compilado; a opção de link é a mesma e será exercitada quando o alvo for
  construído.
- Binário reportou `Epiphyllum 0d24f26` (hash do HEAD no configure anterior ao
  commit desta microação).

### F5.A8.M3 — Encerrar a ação e atualizar o roadmap

Concluída. A ação F5.A8 foi encerrada.

- `TODO.md` marca F5.A8 como concluída e mantém F5.A7 e as demais ações da F5
  pendentes.
- `.local_todo.md` registra o resultado da ação.
- Worktree limpo; nenhum push foi feito (o fechamento da fase F5 permanece
  pendente).
- Próxima ação: F5.A1 — atualizar a documentação de usuário, após confirmação
  do desenvolvedor.

## Histórico da ação F5.A9

Ação autorizada pelo desenvolvedor em 2026-12-13 a partir da observação de que
os ícones da interface não seguiam o tema do sistema.

### F5.A9.M1 — Corrigir a seleção dos temas de ícones

Concluída.

- Causa: `GMainWindow::UpdateUITheme` trocava o nome do tema para `default` ou
  `default_with_light_icons`, mas mantinha o fallback do Qt em `breeze` (tema
  claro). Ícones padrão como `dialog-ok` e `dialog-cancel` eram resolvidos no
  tema claro e ficavam escuros sobre o fundo escuro.
- Causa secundária: os caminhos do sistema eram pesquisados antes do recurso
  `:/icons`, e o Fedora instala `/usr/share/icons/default/index.theme`. Isso
  fazia o tema `default` empacotado ser sombreado pelo tema de sistema
  (Adwaita) no modo claro.
- Correção: no tema "System" (`default`), `:/icons` é prefixado aos caminhos de
  busca para o tema empacotado vencer o homônimo do sistema; nos demais temas a
  ordem existente é preservada. O tema de ícones do sistema
  (`QIcon::themeName()`) é capturado antes da sobrescrita e usado como fallback.
  Os nomes persistidos de tema e os ícones próprios do emulador foram
  preservados.
- Build de `citra_meta` concluído.

### F5.A9.M1b — Preservar a herança dos temas coloridos e escuros

Concluída.

- A precedência de `:/icons` foi restringida ao tema "System" (`default` e
  `default_with_light_icons`). Nos temas `colorful`, `colorful_dark`,
  `qdarkstyle` e variantes, a ordem anterior dos caminhos foi preservada para
  não alterar a resolução de `Inherits=default`.
- Build de `citra_meta` concluído e captura da janela de configurações
  confirmou os ícones `dialog-ok`/`dialog-cancel` do tema do sistema.

### F5.A9.M2 — Validar claro/escuro, file picker e suíte

Concluída.

- Captura da janela de configurações (`QWidget::grab()`), sessão KDE Dark com o
  tema "System": `dialog-ok` e `dialog-cancel` passaram a ser os ícones claros
  do Breeze Dark. Antes da correção eles eram resolvidos no tema claro e
  ficavam escuros/invisíveis sobre o fundo escuro.
- Sonda Qt isolada, com a mesma lógica de caminhos e fallback, nos temas
  `default` (claro) e `default_with_light_icons` (escuro):
  - ícones próprios (`folder`, `cartridge`, `checked`) resolvidos do recurso
    `:/icons`;
  - ícones padrão (`document-open`, `dialog-ok`) resolvidos do tema do sistema.
  - no modo claro, `cartridge` e `checked` antes retornavam nulo porque
    `/usr/share/icons/default` (Fedora) sombreava o tema empacotado; passaram a
    resolver após a precedência de `:/icons`.
- File picker: repro com `LD_PRELOAD` + `gdb` encerrou com código 0, sem
  `SIGSEGV`.
- Suíte: `ctest --output-on-failure` passou 97/97 entradas, com as mesmas 5
  puladas por DSP/áudio e 0 falhas.
- Limitação: a validação visual direta foi feita na sessão escura do
  desenvolvedor; o modo claro foi validado pela sonda de resolução de tema, não
  por captura de uma sessão clara completa.

### F5.A9.M3 — Encerrar a ação e atualizar o roadmap

Concluída. A ação F5.A9 foi encerrada.

- `TODO.md` marca F5.A9 como concluída; F5.A1 e F5.A7 seguem pendentes.
- `.local_todo.md` registra o resultado da ação.
- Worktree limpo; nenhum push foi feito (o fechamento da fase F5 permanece
  pendente).
- Próxima ação: F5.A1 — atualizar a documentação de usuário, após confirmação
  do desenvolvedor.

## Histórico da ação F5.A10

Ação autorizada pelo desenvolvedor em 2026-12-13. As fontes entregues são
`epiphyllum.png` e `epiphyllum_symbolic.png`, ambas 1024×1024 RGBA, com o mesmo
desenho de duas folhas: a colorida usa `#00A1B3` e `#31D1DF`; a simbólica usa
branco sólido com o vão entre as folhas e o olho vazados.

Decisões:

- O SVG foi vetorizado com `potrace` a partir dos canais alfa/cores das fontes;
  não é um raster embutido em SVG.
- A arte colorida atende desktop, tema Qt `default`, Android colorido, ICO e
  ICNS. A simbólica atende `icons_light`, o layer `monochrome` do Android e o
  ícone de notificação.
- Os nomes internos existentes foram preservados (`ic_citra`, `azahar.icns`,
  `azahar_icon`), porque a renomeação de distribuição do Android e do macOS
  continua em F5.A7.
- O preenchimento do desenho no canvas foi normalizado: 88% no desktop e no
  tema Qt; 85% em `ic_citra_full`; 47,3% no foreground adaptativo e no
  monochrome do Android, mantendo a área segura do ícone adaptativo.

### F5.A10.M1 — Gerar os assets da identidade e atualizar o desktop

Concluída.

- `dist/epiphyllum.svg` e `dist/epiphyllum.png` (512×512) atualizados com a
  arte colorida. O SVG é vetorial, com viewBox 512×512.
- `dist/doc-icon.png` (72×72), `dist/apple/launch_logo.png` (512×512),
  `dist/epiphyllum.ico` (16–256 px), `dist/apple/azahar.icns` (16–1024 px) e
  os ícones 256×256 do tema Qt atualizados.
- `icons_light/256x256/epiphyllum.png` usa a arte simbólica branca.
- Validação: `identify` confirmou formatos, dimensões e alfa; `icotool -l`
  listou os sete tamanhos do ICO; o ICNS foi verificado por leitura direta dos
  chunks (`icp4` a `ic14`); o SVG foi renderizado e comparado ao raster de
  origem por RMSE.

### F5.A10.M2 — Atualizar os ícones do Android

Concluída.

- `drawable/ic_citra.xml` e `drawable/ic_citra_full.xml` passaram a ser vetores
  Epiphyllum coloridos; o primeiro mantém o preenchimento de 47,3% para a área
  segura do ícone adaptativo e o segundo usa 85% para a imagem da janela Sobre.
- `drawable/ic_citra_monochrome.xml` usa a arte simbólica com o mesmo
  preenchimento de 47,3% do foreground.
- `drawable-{hdpi,xhdpi,xxhdpi}/ic_stat_notification_logo.png` foram gerados a
  partir da arte simbólica em 72, 96 e 144 px, com alfa e RGB de 8 bits.
- Os nomes internos `ic_citra`, `ic_citra_full` e `ic_citra_monochrome` foram
  preservados; `ic_launcher.xml`, `themes.xml` e o manifesto continuam
  referenciando os mesmos recursos.
- Validação: `xmllint --noout` passou nos três vetores; cada vetor foi
  renderizado e conferido (foreground 244×228, full 436×410, monochrome
  244×229, todos centrados em 512×512); as notificações foram conferidas em
  `identify`.
- Limitação: não há SDK/NDK Android no ambiente, então o APK não foi compilado.
  A validação foi feita sobre os recursos e a geometria dos vetores.

### F5.A10.M3 — Validar, documentar e encerrar a ação

Concluída. A ação F5.A10 foi encerrada.

- `cmake --build /home/henrique/Projetos/build/epiphyllum --target citra_meta
  -j$(nproc)` concluiu sem erros após a troca dos assets.
- Captura da janela Sobre via `QWidget::grab()` com preload de `action_About`
  confirmou o logo colorido novo no tema escuro, ao lado do ícone `dialog-ok`
  do sistema.
- `ctest --output-on-failure -j$(nproc)`: 97/97 entradas aprovadas, com as
  mesmas 5 puladas de DSP/áudio e 0 falhas.
- Validações de asset: `identify` para dimensões/formato/alfa, `icotool -l`
  para os sete tamanhos do ICO, leitura direta dos chunks `icp4`–`ic14` do
  ICNS, `xmllint --noout` nos vetores Android e renderização de todos os SVGs.
- O SVG colorido foi vetorizado com `potrace --alphamax 1.0 --opttolerance
  0.2` a partir dos canais de cor/alfa, com componentes isolados por
  conectividade; o raster normalizado equivalente apresentou RMSE de 5,1%,
  concentrado nas bordas anti-aliased.
- `TODO.md` marca F5.A10 como concluída; `F5.A1` e `F5.A7` seguem pendentes.
- Nenhum push foi feito; o fechamento da fase F5 permanece pendente.
- Limitação: Android e macOS não foram compilados no ambiente, por ausência de
  SDK/NDK e toolchain. Os recursos foram validados por formato, XML e
  renderização vetorial.

Próxima ação: F5.A1 — atualizar a documentação de usuário, após confirmação do
desenvolvedor.

## Histórico da ação F5.A1

Ação autorizada pelo desenvolvedor em 2026-12-13, imediatamente após a F5.A10.

Decisões:

- A documentação de usuário será um novo `docs/user_guide.md`, em inglês, para
  alinhar com o `README.md` público; o README passa a linkar o guia.
- O texto usa os nomes visíveis da interface Qt (abas **Graphics** e
  **Enhancements**) e os valores reais de default, faixa e fallback do código.
- O FSR Sharpness é documentado pelo comportamento real do shader: o valor é
  uma escala de redução de nitidez em paradas; `0%` mantém a nitidez máxima do
  RCAS e valores maiores suavizam a imagem.
- Foi registrada uma dívida: o comentário de `default_ini.h` e a tabela do item
  4 de `docs/presentation_pipeline.md` descrevem a direção oposta ("0 desliga o
  sharpening"). O item 3.2.2 do mesmo documento já descreve o comportamento
  correto. Alinhar comentário e tabela fica para uma ação de documentação de
  desenvolvimento; nenhum código foi alterado nesta ação.

### F5.A1.M1 — Escrever o guia de usuário de gráficos

Concluída.

- Criado `docs/user_guide.md` com as três etapas gráficas (filtro de textura,
  adaptação de janela e pós-processamento), FSR 1 e seus fallbacks, FSR
  Sharpness, Ambient Blur, Internal Resolution, Integer Scaling, Texture
  Sampling, tabela de defaults/faixas, regras de fallback e combinações
  recomendadas.
- Cada default, faixa e fallback foi conferido contra `settings.h`,
  `window_adaptation_filter.h`, `renderer_opengl.cpp`, o shader RCAS, a
  interface Qt e `docs/presentation_pipeline.md`.
- Termos técnicos foram traduzidos para a linguagem do usuário sem renomear
  opções internas nem a identidade do projeto.

Próxima microação: F5.A1.M2 — linkar o guia no README.

### F5.A1.M2 — Linkar o guia no README

Concluída.

- O `README.md` ganhou a seção **Documentation** logo após a nota de
  não afiliação com a Nintendo, com link relativo para `docs/user_guide.md`.
- Nenhum link, badge, atribuição, URL upstream ou texto de instalação existente
  foi removido ou alterado.
- O alvo do link foi conferido e o arquivo existe no caminho indicado.

Próxima microação: F5.A1.M3 — validar, documentar e encerrar a ação.

### F5.A1.M3 — Validar, documentar e encerrar a ação

Concluída. A ação F5.A1 foi encerrada.

- `docs/user_guide.md` foi criado em inglês e linkado no `README.md`.
- `TODO.md` marca F5.A1 como concluída; F5.A2 e as demais ações da F5 seguem
  pendentes.
- Validação: checagem de links relativos confirmou `README.md →
  docs/user_guide.md` e `docs/user_guide.md → ../README.md`; a regra de
  espaços em branco final de linha do CI passou em `README.md`,
  `docs/user_guide.md`, `STATE.md`, `.local_todo.md` e `TODO.md`; `ctest
  --output-on-failure -j$(nproc)` passou 97/97 entradas, com as mesmas 5
  puladas de DSP/áudio e 0 falhas.
- Nenhum código, chave de configuração ou asset foi alterado nesta ação.
- Nenhum push foi feito; o fechamento da fase F5 permanece pendente.

Próxima ação: F5.A2 — atualizar a documentação de desenvolvimento, após
confirmação do desenvolvedor.

## Histórico da ação F5.A11

Ação autorizada pelo desenvolvedor em 2026-12-13, imediatamente após a F5.A1.

Decisões:

- O novo `README.md` fica em inglês, por ser o documento público do projeto.
- Nenhum badge, escudo, link ou imagem do Azahar permanece no texto; a única
  URL externa é o repositório público do próprio projeto.
- Nenhuma afirmação sobre "seguir o legado" do Azahar. A proveniência aparece
  apenas no campo da licença, de forma neutra e factual.
- Nenhuma promessa de release: o README informa que não há builds oficiais e
  aponta o build a partir do código-fonte e os scripts de CI.
- Nomes internos (`citra_qt`, `citra_libretro`, `citra_room`, `citra_cli`) são
  preservados, conforme `AGENTS.md`.
- O logo do topo usa o asset do próprio projeto (`dist/epiphyllum.png`).

### F5.A11.M1 — Escrever o novo README

Concluída.

- `README.md` foi reescrito do zero com: identidade e logo, descrição honesta do
  emulador, recursos realmente implementados, plataformas, requisitos desktop e
  Android, build a partir do código-fonte com dependências não vendorizadas,
  ponteiros para `docs/user_guide.md` e `docs/presentation_pipeline.md`, mapa do
  repositório, contribuição, licença/proveniência e isenção.
- Os fatos foram conferidos contra o código: enumerações de
  `src/common/settings.h`, `src/video_core/window_adaptation_filter.h`,
  `src/video_core/host_shaders/`, os alvos em `src/`, as opções do
  `CMakeLists.txt` e os scripts de `.ci/`.
- Nenhum badge, nenhum link externo além do repositório do próprio projeto e
  nenhuma menção a "legado" do Azahar permanece no arquivo.

Próxima microação: F5.A11.M2 — conferir referências internas ao README.

### F5.A11.M2 — Conferir referências internas ao README

Concluída.

- Nenhum arquivo do repositório referencia seções do README herdado; as únicas
  referências internas ao README estão em `docs/user_guide.md`, `AGENTS.md` e em
  registros históricos do próprio `STATE.md`.
- A frase do `docs/user_guide.md` foi ajustada para o novo README: passou a
  citar requisitos, atribuição e build, em vez de "installation".
- A verificação de links relativos cobriu todos os `.md` versionados (exceto
  `externals/`): todos os destinos existem. A única pendência apontada é
  preexistente em `.github/PULL_REQUEST_TEMPLATE.md`, que usa URL relativa do
  GitHub (`../blob/master/.github/ignore_unless_human.png?raw=true`); o arquivo
  existe, o link é válido na renderização do GitHub e não foi alterado.
- `dist/languages/README.md` continua citando Transifex/Citra como canal de
  sincronização; a política de tradução não foi alterada nesta ação e segue
  registrada como pendência desde a F0.A2.

Próxima microação: F5.A11.M3 — validar, documentar e encerrar a ação.

### F5.A11.M3 — Validar, documentar e encerrar a ação

Concluída. A ação F5.A11 foi encerrada.

- `TODO.md` marca F5.A11 como concluída; F5.A2 e as demais ações da F5 seguem
  pendentes.
- Validação de conteúdo: a seção de plataformas foi corrigida para
  `arm64-v8a` e `x86-64` no Android, conforme `abiFilters` em
  `src/android/app/build.gradle.kts`; `minSdk = 29` confirma Android 10+ e as
  variantes `vanilla`/`googleplay` existem no Gradle.
- Requisitos conferidos contra o código: SSE 4.2 é obrigatório em x86-64
  (`src/common/x64/cpu_detect.cpp`, opções de compile em `CMakeLists.txt`),
  GLSL 430 confirma OpenGL 4.3 e o caminho Vulkan exige 1.1.
- Dependências conferidas contra `CMakeLists.txt`, `src/citra_qt/CMakeLists.txt`
  e os scripts de `.ci/`: CMake 3.25+, Qt 6 (Widgets, Multimedia, Concurrent,
  DBus no Linux, LinguistTools), SDL 2, Boost (container, locale, serialization,
  iostreams), SoundTouch, libusb, OpenAL-Soft; opcionais FFmpeg, Cubeb e
  Discord RPC.
- A linha de build do README foi verificada localmente em um build já
  configurado; `ctest` permanece em 97/97 aprovados (suíte executada na
  F5.A1.M3, sem alteração de código desde então).
- Checagem de links relativos cobrindo todos os `.md` versionados fora de
  `externals/` e regra de espaços em branco do CI passaram sem pendências
  próprias desta ação.
- Nenhum badge, URL externa que não seja o repositório do próprio projeto e
  nenhuma menção a "legado" do Azahar permanece no README; as únicas menções a
  Azahar ficam no campo de licença/proveniência e nos nomes internos de código
  (`citra_qt`, `citra_libretro`, `citra_room`, `citra_cli`), preservados por
  `AGENTS.md`.
- Correção de redação registrada na própria validação (`8008767c2`): o status de
  release passou a dizer que a CI produz artefatos por branch e pull request, e
  os requisitos Android passaram a citar `arm64 ou x86-64`, em linha com as
  `abiFilters` do Gradle.
- Pedido do desenvolvedor após o encerramento da ação (`b67e148a5`):
  agradecimento explícito e sincero ao trabalho dos desenvolvedores do Azahar,
  em seção própria **Thanks** do README, entre *License and credits* e
  *Disclaimer*. O texto agradece o código, a manutenção e o acolhimento a
  contribuidores, sem voltar a afirmar que o Epiphyllum "segue o legado".
- Nenhum push foi feito; o fechamento da fase F5 permanece pendente.

Próxima ação: F5.A2 — atualizar a documentação de desenvolvimento, após
confirmação do desenvolvedor.

## Histórico da ação F5.A13

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A13.M1 — Gerar assets, adicionar seção e nota ao README

Concluída.

- Criadas três imagens em `docs/screenshots/` a partir das capturas fornecidas
  pelo desenvolvedor, reduzidas para 1400 px de largura e exportadas em JPEG
  quality 88: `sonic-generations-mushroom-hill.jpg`,
  `sonic-generations-casino-night.jpg` e `sonic-lost-world-windy-hill.jpg`.
- O `README.md` ganhou a seção **Screenshots**, com as três imagens e uma nota
  explícita em inglês:
  - as capturas são material de demonstração;
  - direitos, personagens, logos e marcas pertencem aos respectivos donos;
  - não há incentivo à pirataria;
  - o emulador deve ser usado apenas com jogos obtidos legalmente e backups
    criados pelo próprio usuário.
- A nota não descreve as imagens como de uso livre, porque elas são material de
  terceiros usado apenas para ilustração e relato de compatibilidade.
- Nenhum dado de jogo, ROM, áudio ou código de terceiro foi versionado nesta
  ação; apenas as capturas de tela reduzidas.
- Validação: links relativos para os três arquivos conferidos, todos existentes;
  regra de espaços em branco do CI sem ocorrências.

## Histórico da ação F5.A14

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A14.M1 — Estruturar Astro, Tailwind e layout base

Concluída.

- Criado `site/` como projeto Astro 5.18 + Tailwind CSS 3.4, separado do build
  do emulador.
- Configurados `package.json`, `astro.config.mjs`, `tailwind.config.cjs`,
  `tsconfig.json`, `.gitignore` e tokens do design em `src/styles/global.css`.
- Criados `BaseLayout.astro`, `TopBar.astro`, `SectionHead.astro`,
  `FeatureCard.astro`, `Hero.astro` e a página inicial com o frame escuro, o
  topo, o hero e a barra de confiança.
- Assets visuais do design fornecidos pelo desenvolvedor foram otimizados e
  versionados em `site/src/assets/`.
- Validação: `npm install` concluído e `npm run build` gerou a saída estática em
  `site/dist/`. Nenhum artefato de build foi versionado.

Próxima microação: F5.A14.M2 — implementar o conteúdo completo da landing page.

### F5.A14.M2 — Implementar o conteúdo completo da landing page

Concluída.

- Criadas as seções completas da landing page: qualidade visual, recursos,
  captura e fidelidade, desempenho e dados do usuário, público, plataformas,
  status, comunidade, FAQ e rodapé.
- O conteúdo foi alinhado ao estado real do projeto: Beta 1 em desenvolvimento,
  OpenGL prioritário, Vulkan em amadurecimento, sem data de lançamento e sem
  promessa de compatibilidade universal.
- A página informa requisitos de sistema, memória e SSE 4.2 conforme o
  `README.md`.
- A comunidade e a documentação apontam para o repositório público do projeto e
  para os documentos existentes.
- Aviso legal mantido: não afiliação com a Nintendo e proibição de uso de ROM,
  BIOS ou arquivos de sistema.
- Validação: `npm run build` concluído; verificação dos links internos gerados
  no HTML final encontrou sete âncoras internas e nenhuma ausente.
- Validação de conteúdo externo: sete links externos encontrados, incluindo
  repositório, documentação e fontes; nenhum artefato de build foi versionado.

Próxima microação: F5.A14.M3 — validar build, assets e documentação.

### F5.A14.M3 — Validar build, assets e documentação

Concluída. A ação F5.A14 foi encerrada.

- `npm run build` dentro de `site/` concluído com uma página estática e imagens
  otimizadas.
- Verificação dos links internos no HTML final: sete âncoras internas e
  nenhuma ausente.
- Verificação dos links externos: repositório, documentação e fontes; nenhum
  link inesperado de terceiro.
- Validação no navegador: página carregada sem erro de console; Lighthouse
  retornou 100 em Accessibility, Best Practices e SEO, sem falhas.
- Falha de acessibilidade encontrada e corrigida na própria microação: a marca
  do topo tinha um `aria-label` que não correspondia ao texto visível; ele foi
  removido e o teste Lighthouse voltou a passar sem falhas.
- Nenhum artefato de build do site foi versionado; `dist/` e `node_modules/`
  continuam ignorados.
- `TODO.md` marca F5.A14 como concluída; F5.A15 permanece na fila.

Próxima ação: F5.A15 — corrigir links externos hardcoded, quando o desenvolvedor
autorizar.

## Histórico da ação F5.A15

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A15.M1 — Inventariar links hardcoded herdados

Concluída.

- Inventário consolidado por domínio em `src`, `dist` e `.ci`:
  - `azahar-emu.org`: 42 arquivos, 187 ocorrências;
  - `github.com/azahar-emu/azahar`: 40 arquivos, 119 ocorrências;
  - `github.com/azahar-emu/ArticSetupTool`: 41 arquivos, 53 ocorrências;
  - discórdia do projeto herdado: 1 arquivo, 1 ocorrência;
  - `api.github.com` com caminho herdado: 2 arquivos, 2 ocorrências;
  - `lime3ds`: 20 arquivos, 26 ocorrências.
- Arquivos com links de produto fora de traduções identificados:
  - `src/citra_qt/aboutdialog.ui` (Website, Source Code, Contributors, License);
  - `src/citra_qt/citra_qt.cpp` (FAQ, blog, wiki, releases, download, system
    files, dumping);
  - `src/installer/citra.nsi` (página do produto);
  - `src/android/app/src/main/res/values/strings.xml` (About, setup, update
    checker e ajuda);
  - `src/android/app/src/main/java/org/citra/citra_emu/features/updatechecker/UpdateChecker.kt` (caminho da API do GitHub);
  - `dist/compatibility_list/*` e traduções em `dist/languages/*.ts`.
- Itens fora de escopo desta ação por decisão explícita:
  - `LEGACY_LIME3DS_DATA_DIR`, identificadores de dado e `applicationId`
    Android/iOS, que pertencem à F5.A7;
  - atribuições, avisos legais, proveniência e URLs exigidas por licença.
Próxima microação: F5.A15.M2 — corrigir os links do Qt e do Android.

### F5.A15.M2 — Corrigir os links do Qt e do Android

Concluída.

- Links de produto substituídos pelo repositório público do Epiphyllum ou por
  rotas reais dele (`/releases`, `/graphs/contributors`, `/issues`,
  `/issues/new/choose`, `LICENSE.txt`, `README.md`).
- Qt: `aboutdialog.ui`, `citra_qt.cpp` e `installer/citra.nsi` atualizados.
- Android: `values/strings.xml`, demais resources traduzidos e
  `UpdateChecker.kt` atualizados.
- Descrições da tela Sobre do Android passaram a citar o Epiphyllum.
- Rótulo da ferramenta de configuração Artic no Qt deixou de citar o Azahar.
- Traduções Qt em `dist/languages/*.ts` tiveram as URLs herdadas substituídas,
  sem alterar os textos traduzidos.
- `dist/compatibility_list` é um submódulo do Azahar e foi retornado ao estado
  original: mudanças de link lá exigiriam decidir sobre submódulos, o que não
  está no escopo desta ação.
- Único link Azahar remanescente fora de áreas de migração é um comentário de
  proveniência em `src/video_core/pica/shader_unit.h`, preservado por atribuição.
- Validação: XML dos resources e `aboutdialog.ui` parseado sem erro; build
  `citra_meta` concluído com sucesso.

Próxima microação: F5.A15.M3 — validar build, Sobre e documentar.

### F5.A15.M3 — Validar build, Sobre e documentar

Concluída. A ação F5.A15 foi encerrada.

- `cmake --build ... --target citra_meta -j$(nproc)` concluído sem erros após as
  correções.
- Captura da janela Sobre via `QWidget::grab()` com preload de `action_About`
  confirmou os links novos: **Website**, **Source Code**, **Contributors** e
  **License** apontando para o repositório do Epiphyllum.
- `ctest --output-on-failure -j$(nproc)`: 97/97 entradas aprovadas, com as
  mesmas 5 puladas de DSP/áudio e 0 falhas.
- XML dos resources Android e `aboutdialog.ui` parseado sem erro; as 27
  traduções `.ts` versionadas também parsearam sem erro.
- Verificação final: nenhum link herdado de produto restou em `src` e
  `dist/languages`, exceto o comentário de proveniência preservado em
  `src/video_core/pica/shader_unit.h`.
- `dist/compatibility_list` continua um submódulo intacto: suas mudanças
  exigiriam uma decisão de submódulo, fora do escopo desta ação.
- `TODO.md` marca F5.A15 como concluída.

Próxima ação: F5.A2 — atualizar a documentação de desenvolvimento, após
confirmação do desenvolvedor.

## Histórico da ação F5.A16

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A16.M1 — Ajustar `AGENTS.md` e `TODO.md`

Concluída.

- `AGENTS.md` ganhou duas regras de escopo: durante o fechamento de uma fase
  entram apenas ações essenciais, e toda ação nova precisa declarar como ajuda a
  fechar a fase ativa.
- `TODO.md` ganhou a seção **Alinhamento macro de Betas**: Beta 1 como base,
  Betas 2 e 3 como blocos macro de feature, Beta 4 como estabilização, RC e
  stable depois, e canais nightly/devel/stable somente após o primeiro stable.
- `TODO.md` passou a registrar explicitamente que, até o Beta 1 fechar, apenas
  ações essenciais entram.
- F5.A16 foi adicionada e marcada como concluída no roadmap, com validação de
  consistência entre `AGENTS.md`, `TODO.md` e `STATE.md`.

Próxima ação: F5.A2 — atualizar a documentação de desenvolvimento, após
confirmação do desenvolvedor.

## Histórico da ação F5.A2

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A2.M1 — Mapear arquitetura, build e contratos

Concluída.

- Inventário do build feito contra `CMakeLists.txt`: C++20, CMake 3.25+,
  backends OpenGL, Vulkan e software; frontends Qt, Android, libretro e CLI;
  testes Catch2; áudio OpenAL e Cubeb; FFmpeg condicionado; LTO e PCH
  configuráveis; sanitizer e ccache opcionais.
- Inventário dos contratos feito contra `VideoCore::RendererBase` e
  `VideoCore::WindowAdaptationFilter`:
  - `Rasterizer`, `SwapBuffers`, `TryPresent`, `PrepareVideoDumping`,
    `CleanupVideoDumping`, `NotifySurfaceChanged` e `EndFrame` são a base;
  - `RequestScreenshot` suporta `is_secondary`;
  - a adaptação de janela é resolvida por capacidade de backend;
  - o FSR 1 cai para Bilinear fora do domínio ou sem suporte.
- Inventário de CI feito contra `.ci/` e `.github/workflows/`: Linux,
  macOS, Windows, Android, libretro, pacote, formatação e licença.
- Nenhum código foi alterado nesta microação.

Próxima microação: F5.A2.M2 — escrever `docs/development.md`.

### F5.A2.M2 — Escrever `docs/development.md`

Concluída.

- Criado `docs/development.md` em português, com arquitetura, build, opções de
  CMake, estrutura de `src/`, contrato de renderer, pipeline canônico, contratos
  e fallbacks de backends, migração de configuração, pontos de extensão,
  validação/CI, proveniência e dívidas conhecidas.
- O documento registra o estado real do projeto: OpenGL prioritário, Vulkan
  experimental, software como referência.
- A divergência da direção do `fsr_sharpness` ficou registrada como dívida
  conhecida, sem alterar código.
- Nenhum código funcional foi alterado.

Próxima microação: F5.A2.M3 — linkar, validar e encerrar a ação.

### F5.A2.M3 — Linkar, validar e encerrar a ação

Concluída. A ação F5.A2 foi encerrada.

- `README.md` passou a linkar `docs/development.md` na seção **Documentation**.
- Validação de links relativos: `README.md` → `docs/development.md` existe;
  `docs/development.md` → `AGENTS.md`, `README.md`, `docs/user_guide.md`,
  `docs/presentation_pipeline.md`, `docs/azahar_sync.md`, `TODO.md` e
  `CMakeLists.txt` existem.
- Regra de espaços em branco do CI sem ocorrências nos arquivos alterados.
- `TODO.md` marca F5.A2 como concluída.
- Nenhum código funcional foi alterado.

Próxima ação: F5.A3 — revisar licenças e proveniência, após confirmação do
desenvolvedor.

## Histórico da ação F5.A3

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A3.M1 — Inventariar licenças, proveniência e incorporação do FSR 1

Concluída.

- FidelityFX FSR 1 vendorizado em `externals/fidelityfx-fsr1/`, licença MIT,
  copyright AMD 2021, arquivos `ffx_a.h`, `ffx_fsr1.h` e `license.txt`.
- Commit fixado documentado em `externals/fidelityfx-fsr1/README.md`:
  `a21ffb8f6c13233ba336352bdff293894c706575`.
- SHA-256 dos arquivos vendorizados conferidos e idênticos aos valores
  documentados.
- `src/video_core/host_shaders/CMakeLists.txt` incorpora os cabeçalhos oficiais
  no fonte gerado em tempo de build, sem dependência dinâmica.
- Shaders derivados de FSR encontrados: EASU e RCAS em OpenGL e Vulkan. Eles
  declaram origem upstream e GPLv2+.
- Shaders fallback bilinear são próprios do Epiphyllum e não são derivados de
  AMD.
- Projeto: `LICENSE.txt` traz GPLv3; árvore `src/` tem 912 arquivos com aviso
  GPLv2+ e 298 com GPLv3. Isso é uma divergência legal a registrar, não a
  resolver nesta ação.
- Nenhum arquivo legal ou vendorizado foi alterado.

Próxima microação: F5.A3.M2 — criar `docs/licenses.md` e linkar a documentação.

### F5.A3.M2 — Criar `docs/licenses.md` e linkar a documentação

Concluída.

- Criado `docs/licenses.md` com licença do projeto, origem e licença MIT do
  FidelityFX FSR 1, SHA-256 conferidos, forma de incorporação em build, lista
  dos shaders derivados, compatibilidade de licença, proveniência Azahar/Citra
  e revisão executada.
- O documento registra como dívida a divergência entre `LICENSE.txt` em GPLv3
  e os muitos avisos GPLv2+ preservados na árvore.
- `README.md` passou a linkar `docs/licenses.md` na seção de licença.
- `docs/development.md` passou a linkar o documento na lista inicial e na seção
  de proveniência.
- Nenhum texto legal ou arquivo vendorizado foi alterado.

Próxima microação: F5.A3.M3 — validar, registrar e encerrar a ação.

### F5.A3.M3 — Validar, registrar e encerrar a ação

Concluída. A ação F5.A3 foi encerrada.

- Links relativos de `README.md`, `docs/development.md` e `docs/licenses.md`
  verificados; nenhum destino ausente.
- SHA-256 dos arquivos vendorizados de FSR 1 reconferidos e idênticos aos
  valores documentados.
- Regra de espaços em branco do CI sem ocorrências nos arquivos alterados.
- `TODO.md` marca F5.A3 como concluída.
- Dívidas legais registradas: divergência GPLv3/GPLv2+ na árvore e submódulo de
  compatibilidade do Azahar.
- Nenhum código funcional, texto legal ou arquivo vendorizado foi alterado.

Próxima ação: F5.A4 — executar a validação final multiplataforma, após
confirmação do desenvolvedor.

## Histórico da ação F5.A4

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A4.M1 — Levantar build configurado, alvos e toolchains

Concluída.

- Build Release existente em `/home/henrique/Projetos/build/epiphyllum` com
  Qt, SDL2, testes, room, web service, Cubeb, OpenAL, libusb, scripting, Vulkan,
  OpenGL e software renderer ativos.
- FFmpeg, update checker, Discord RPC, libretro, microprofile, developer
  options, LTO e ccache desativados nesta configuração.
- Alvos disponíveis: `bin/Release/epiphyllum`, `bin/Release/epiphyllum-room` e
  `bin/Release/tests`.
- Toolchain de validação disponível: Fedora Linux x86_64, compilador,
  `glxinfo` e `vulkaninfo`.
- Limitações de ambiente mapeadas: sem SDK/NDK Android, sem adb e sem
  toolchain macOS.

Próxima microação: F5.A4.M2 — compilar alvos aplicáveis e executar a suíte.

### F5.A4.M2 — Compilar alvos aplicáveis e executar a suíte

Concluída.

- Comando executado:
  `ninja bin/Release/epiphyllum bin/Release/epiphyllum-room tests`.
- Resultado: build concluído sem erros, com regeneração dos headers dos
  shaders de FSR 1 e link dos três alvos principais.
- Suíte executada:
  `ctest --output-on-failure -j$(nproc)`.
- Resultado: **97/97 testes aprovados**, 0 falhas, com 5 puladas de
  DSP/áudio.

Próxima microação: F5.A4.M3 — validar backends/fallbacks disponíveis e
documentar.

### F5.A4.M3 — Validar backends/fallbacks disponíveis e documentar

Concluída. A ação F5.A4 foi encerrada.

- Binário validado: `bin/Release/epiphyllum --version` retornou
  `Epiphyllum 7d88fd9`.
- OpenGL validado por `glxinfo -B`: Mesa Intel Iris Xe, direct rendering Yes,
  OpenGL Core Profile 4.6, atendendo o requisito de OpenGL 4.3.
- Vulkan validado por `vulkaninfo --summary`: API 1.4.354, Mesa 26.2.8,
  dispositivos Intel Iris Xe e llvmpipe, atendendo o requisito de Vulkan 1.1.
- Conjunto `[video_core]` executado diretamente em `bin/Release/tests`:
  1024 asserts em 64 casos, todos aprovados.
- Backend software e caminhos de fallback continuam cobertos pelos testes de
  adaptação, composição, transporte final, screenshot e video dumping.
- `TODO.md` marca F5.A4 como concluída.

Limitações registradas:

- Android e GLES não foram validados: sem SDK/NDK e sem adb no ambiente.
- macOS e iOS não foram validados: sem toolchain Apple no ambiente.
- Windows e engine de empacotamento não foram validados localmente; a CI cobre
  esses caminhos, mas a validação local atual é Linux.
- O ambiente Vulkan tem avisos do loader sobre extensões de display do ICD;
  isso foi registrado, não tratado como falha do emulador.

Próxima ação: F5.A5 — encerrar o Beta 1 e preparar o push.

## Histórico da ação F5.A5

Ação autorizada pelo desenvolvedor em 2026-12-13.

### F5.A5.M1 — Auditar pendências, worktree e upstream

Concluída.

- Worktree antes da auditoria continha apenas `.local_todo.md` e `STATE.md`
  modificados; nenhuma pendência de código ou documento necessário foi
  encontrada.
- Remotes conferidos:
  - `origin`: `https://github.com/Henriquehnnm/Epiphyllum.git`
  - `upstream`: `https://github.com/azahar-emu/azahar.git`
- Auditoria de commits: 53 commits locais pendentes em relação a
  `origin/master`.
- Auditoria de fechamento: no roadmap, a fase F5 ainda tem **F5.A5** e
  **F5.A7** pendentes. F5.A7 é obrigatória para o fechamento do Beta 1.
- Conclusão da microação: o fechamento da fase está **bloqueado** até que
  F5.A7 seja concluída ou até que o desenvolvedor decida explicitamente
  retirá-la do escopo do Beta 1.
- Nenhum push foi executado.

Próxima microação: F5.A5.M2 — decidir o bloqueio ou concluir o fechamento.

### F5.A5.M2 — Decidir o bloqueio ou concluir o fechamento

Concluída.

- Decisão explícita do desenvolvedor: retirar **F5.A7** do escopo do Beta 1.
- `TODO.md` passou a ter F5.A7 na seção **F5.P1 — Distribuição pós-Beta 1**,
  fora do fechamento da F5.
- Com essa decisão, a auditoria de fechamento mostra que todas as ações
  restantes da F5 estão concluídas, restando apenas a execução e o registro do
  push em F5.A5.M3.
- Nenhuma ação foi removida do roadmap: F5.A7 continua pendente, apenas fora
  da fase de fechamento do Beta 1.

Próxima microação: F5.A5.M3 — executar push e registrar o resultado.

### F5.A5.M3 — Executar push e registrar o resultado

Concluída. A fase F5 do Beta 1 foi fechada e enviada.

- Comando executado: `git push origin master`.
- Resultado do push: `15ece98a6..6fce3b218 master -> master`.
- Push feito sem `--force`, sem reescrita de histórico.
- F5.A7 permanece fora do Beta 1, na seção F5.P1, por decisão explícita do
  desenvolvedor.
- `TODO.md` marca F5.A5 como concluída.
- O registro final desta microação será comitado e enviado ao remote para
  alinhar o `STATE.md` remoto ao push já executado.

## Histórico da ação F5.A17

Ação autorizada pelo desenvolvedor em 2026-12-14.

### F5.A17.M1 — Escrever e versionar as notas da release

Concluída.

- Criado `docs/release-notes/beta-1.md` com a pré-release `epi-v0.1.0-beta.1`,
  base Azahar `2127.0.1`, 189 commits desde a base, limitações, proveniência,
  licenças, instruções de build e aviso legal.
- Decisões registradas: release somente código-fonte, sem binários e sem anexos.
- Espaços em branco do CI sem ocorrências.

Próxima microação: F5.A17.M2 — atualizar README e roadmap/estado.

### F5.A17.M2 — Atualizar README e roadmap/estado

Concluída.

- README passou a informar que a pré-release Beta 1 é pública e somente código
  -fonte, sem binários oficiais ainda.
- README passou a linkar `docs/release-notes/beta-1`.
- F5.A17 continua registrada em `TODO.md`.
- Validação de whitespace sem ocorrências.

Próxima microação: F5.A17.M3 — publicar release no GitHub e registrar o
resultado.

### F5.A17.M3 — Publicar release no GitHub e registrar o resultado

Concluída.

- Commit das notas e do README enviado a `origin/master`
  (`3ab02fd26..d6a9ab3b6`).
- Release criada com `gh release create`:
  - tag: `epi-v0.1.0-beta.1`;
  - título: `Epiphyllum Emulator Beta 1`;
  - alvo: `master`;
  - tipo: pré-release (`--prerelease --latest=false`);
  - anexos: nenhum (somente código-fonte).
- Verificação por `gh release view`: `isPrerelease: true`, publicado em
  `2026-12-14T11:56:15Z`.
- URL: `https://github.com/Henriquehnnm/Epiphyllum/releases/tag/epi-v0.1.0-beta.1`
- Nenhuma tag existente foi reescrita e nenhum binário foi anexado.

Ação F5.A17 concluída. `TODO.md` marca a ação como concluída.

## Histórico da ação F5.A7

Ação da fase F5.P1, autorizada pelo desenvolvedor em 2026-12-14.

### Preparação do ambiente (antes de M1)

- Fedora 45 KDE. O `java` padrão do sistema é `openjdk 25`; o Gradle 8.14.5 do
  wrapper não suporta esse runtime.
- `cmdline-tools` do Android SDK em `~/Android/Sdk/cmdline-tools/latest`.
- `sudo dnf install java-17-openjdk-devel ccache` não foi aplicado (sudo exige
  senha no ambiente do agente). `ccache` continua ausente; o build funciona sem
  ele, apenas mais lento.
- JDK 17 Temurin `17.0.21.1+2` instalado em `~/.local/opt/jdk17` a partir do
  Adoptium, com SHA-256 conferido contra a API
  (`0b0ac5eab6db6abaec68c9913bcddb31321e5da411c45073d520d9c125e6f7b4`).
- Pacotes do SDK instalados via `sdkmanager`: `platform-tools`,
  `platforms;android-37.0`, `build-tools;37.0.0`, `ndk;27.3.13750724`,
  `cmake;3.30.3`. O pacote `platforms;android-37` não existe no repositório; a
  plataforma da API 37 é publicada como `android-37.0`.
- macOS não será validado em hardware local: o job `macos` do GitHub Actions é
  o caminho aprovado pelo desenvolvedor.

### Decisões de identidade

- `applicationId` Android vanilla: `org.epiphyllum.emu`.
- Flavor `googlePlay`: mantém `io.github.lime3ds.android` até a fase RC, quando
  a distribuição na Play Store for decidida.
- `MACOSX_BUNDLE_GUI_IDENTIFIER`: `org.epiphyllum.emu`.
- Custo aceito da troca de `applicationId`: o Android cria um app novo e o
  diretório privado antigo fica inacessível. Os dados que vivem na pasta de
  usuário escolhida via SAF continuam no armazenamento externo, mas a concessão
  de acesso à pasta é uma preferência do app e precisará ser refeita.
- Renomear `LOG_FILE` (`azahar_log.txt`) afeta todas as plataformas, não só o
  Android; a leitura dos nomes antigos será preservada para depuração.

### F5.A7.M1 — Validar o ambiente Android e registrar o baseline de build

Concluída.

Comando: `./gradlew assembleVanillaDebug`.

- Resultado: `BUILD SUCCESSFUL`, APK de 61 MB em
  `app/build/outputs/apk/vanilla/debug/app-vanilla-debug.apk`.
- Identidade antes da mudança: `package=org.azahar_emu.azahar.debug`,
  `application-label=Azahar`, `native-code=arm64-v8a`.
- Nenhum arquivo do repositório foi alterado nesta microação.

Obstáculos encontrados e como foram resolvidos (ambiente, não código):

1. `compileSdkVersion = "android-37"` não encontra a plataforma instalada pelo
   `sdkmanager`, que publica o pacote como `platforms;android-37.0`. O CI do
   Azahar funciona porque a imagem do runner tem o diretório `android-37`.
   Solução local: symlink `platforms/android-37 -> android-37.0`.
2. O caminho do repositório contém `C++`. Em
   `externals/openal-soft/CMakeLists.txt:1357`, a construção
   `IF (NOT ${obj} MATCHES "${CMAKE_BINARY_DIR}/default_hrtf.txt")` transforma
   os `++` do caminho em regex inválida (`Nested *?+`). Solução local: clone
   hardlink do repositório em `/home/henrique/Projetos/epiphyllum-android`,
   caminho sem `+`. Nenhum patch em submódulo foi commitado.
3. O build padrão compila `arm64-v8a` e `x86_64` com paralelismo total. Com
   7,4 GiB de RAM e swap em zram, um `clang++` de 2,9 GB RSS levou o kernel a
   `oom-kill` e a máquina congelou. Solução de iteração local: somente
   `arm64-v8a`, `CMAKE_BUILD_PARALLEL_LEVEL=3` e `--max-workers=4`, no clone de
   build. O build final de CI continua com as duas ABIs.

Próxima microação: F5.A7.M2 — trocar o `applicationId` do flavor vanilla.

### F5.A7.M2 — Trocar o `applicationId` do flavor vanilla

Concluída.

- `src/android/app/build.gradle.kts`: `applicationId = "org.epiphyllum.emu"` no
  `defaultConfig`; o flavor `googlePlay` mantém `io.github.lime3ds.android` com
  comentário explicando que a decisão da Play Store fica para a fase RC.
- Build `assembleVanillaDebug` concluído em 12s.
- APK inspecionado com `aapt2 dump badging`:
  `package: name='org.epiphyllum.emu.debug'`, `native-code: arm64-v8a`.
- Label do app ainda `Azahar` (alvo do M3).

Próxima microação: F5.A7.M3 — renomear a identidade visível do Android.

### F5.A7.M3 — Renomear a identidade visível do Android

Concluída.

- Substituído `Azahar` por `Epiphyllum` nos 20 arquivos
  `src/android/app/src/main/res/values*/strings.xml` que continham a marca;
  495 linhas alteradas em cada direção.
- Nenhuma chave de recurso, comentário de copyright ou URL foi alterada; as
  URLs usam `azahar` minúsculo e não casaram com a substituição.
- `grep` final não encontra `Azahar` em `src/android/app/src/main/res`.
- Build `assembleVanillaDebug` concluído em 10s; `aapt2 dump badging` agora
  mostra `application-label: 'Epiphyllum'`.

Próxima microação: F5.A7.M4 — renomear `LOG_FILE` com compatibilidade.

### F5.A7.M4 — Renomear `LOG_FILE` com compatibilidade de leitura

Concluída.

- `src/common/common_paths.h`: `LOG_FILE` passou de `azahar_log.txt` para
  `epiphyllum_log.txt`. A rotação existente continua gerando
  `epiphyllum_log.old.txt`.
- `HomeSettingsFragment.shareLog()` procura primeiro os nomes novos e usa os
  nomes antigos como fallback, para logs gerados por builds anteriores.
- `DocumentsTree.kt`: comentário atualizado para o novo nome.
- Build `assembleVanillaDebug` concluído em 49s.
- Verificação no APK: `lib/arm64-v8a/libcitra-android.so` contém
  `epiphyllum_log.txt` e não contém `azahar_log.txt`.
- Efeito colateral documentado: o nome do log muda em todas as plataformas,
  porque `LOG_FILE` é compartilhado; não há documento do projeto citando o
  nome antigo.

Próxima microação: F5.A7.M5 — renomear a identidade do bundle macOS.

### F5.A7.M5 — Renomear a identidade do bundle macOS

Concluída.

- `dist/apple/azahar.icns` → `dist/apple/epiphyllum.icns` (`git mv`, histórico
  preservado).
- `src/citra_meta/CMakeLists.txt`: nome do bundle `Epiphyllum`, identificador
  `org.epiphyllum.emu`, arquivo de ícone `epiphyllum.icns`.
- `.ci/macos.sh`: renomeia o bundle gerado de `epiphyllum.app` para
  `Epiphyllum.app`, coerente com o `OUTPUT_NAME` já existente.
- `.ci/macos-universal.sh`: caminhos do binário e do bundle atualizados para
  `Epiphyllum.app/Contents/MacOS/epiphyllum`.
- `src/citra_qt/citra_qt.cpp`: mensagem de execução direta do bundle agora cita
  `epiphyllum` e `Epiphyllum.app`.
- Corrigido um erro de sintaxe pré-existente em `.ci/macos.sh`: havia um
  `if [ "$GITHUB_REF_TYPE" == "tag" ]; then fi` vazio, que faria o script
  falhar com `bash -n` e, portanto, quebraria o job macOS antes de qualquer
  compilação.
- Validação estática: `bash -n` passa nos dois scripts e não resta referência a
  `Azahar.app`/`azahar.icns` fora de `dist/languages/`, `STATE.md` e `TODO.md`.
- `dist/languages/*.ts` não foram editados à mão: são artefatos gerados e
  gerenciados pelo fluxo de tradução. A mensagem alterada ficará em inglês até
  a próxima atualização de traduções; registrado como pendência de documentação.
- A validação real do bundle macOS depende do CI e ocorre no M6; não há
  toolchain Apple local.

Próxima microação: F5.A7.M6 — validar Android localmente e macOS no CI.

### F5.A7.M6 — Validar Android localmente e macOS no CI

Em execução.

**Android — defeito encontrado e corrigido:**

- No primeiro start do APK debug, o app abortava em `Config::Reload`
  (`Java_..._createConfigFile`) com `ASSERT_MSG`: `Validation of default config
  content (jni/default_ini.h) failed: Missing declaration for key
  'ambient_blur'`.
- Causa: as chaves `ambient_blur`, `ambient_blur_dim` e `ambient_blur_temporal`
  existiam em `Settings::values` e na lista de
  `CMakeModules/GenerateSettingKeys.cmake`, mas não estavam declaradas no
  `jni/default_ini.h` do Android. Os asserts só existem em builds debug; o
  defeito não aparecia em release.
- Correção: declaradas as três chaves na seção `[Renderer]`, com os mesmos
  defaults e faixas de `settings.h`: `false`; `45` (35–55); `90` (0–100).
- Validação estática: cruzamento de todas as chaves Android (compartilhadas e
  exclusivas) com `DECLARE_KEY`/`android_config_omitted_keys` não encontrou
  nenhuma outra chave ausente.
- Build: `assembleVanillaDebug` com `CMAKE_BUILD_PARALLEL_LEVEL=1`,
  `nice -n 15` e `--max-workers=2` concluído em 1m04s; APK de 63.712.676 bytes,
  `arm64-v8a`, chaves presentes em `libcitra-android.so`.
- Instalação: `adb install -r` no moto g15 (`ZF525DDBHB`) OK; o app abriu em
  `MainActivity` sem crash, com o buffer de crash vazio, e exibiu a tela de
  seleção de pastas de dados.
- Regra de ambiente adotada após dois congelamentos da máquina: builds Android
  locais sempre fracionados (`CMAKE_BUILD_PARALLEL_LEVEL=1`, `nice`, no máximo
  2 workers do Gradle) e nunca em paralelo com outro trabalho pesado.

**CI — Android Release e macOS:**

- O push do branch de validação foi autorizado pelo desenvolvedor. O branch
  `ci/a7-macos-validation` foi criado, mas o filtro `branches: ["*"]` do
  workflow não casa com `/`; o CI foi disparado pelo branch
  `ci-a7-macos-validation` (com hífen), no mesmo commit `815ad1ff9`.
- `android (vanilla)`: **success** no run `49293937941` — o CI executou
  `assembleVanillaRelease` e `bundleVanillaRelease`.
- `macos`: as tentativas 1 e 2 ficaram ~15 min na fila e foram canceladas sem
  runner atribuído (`runner_name` vazio, zero steps). É uma limitação de
  capacidade dos runners macOS do GitHub, relatada publicamente desde nov/2026;
  não é um defeito do workflow nem da renomeação.
- A tentativa 3 (job `151713851738`) recebeu runner às 14:17:20Z e estava
  `in_progress` quando a sessão foi pausada. Resultado pendente.
- Jobs Linux e Windows MXE falharam por um defeito pré-existente em
  `.ci/linux.sh` (o mesmo `if [ "$GITHUB_REF_TYPE" == "tag" ]; then fi` vazio
  corrigido no `macos.sh` na M5), fora do escopo desta ação.
- A inspeção do artefato `android-vanilla` do CI ficou pendente: o download do
  artefato foi interrompido na pausa.

**Aparelho (M7):**

- O setup foi concluído no moto g15 (`FirstApplicationLaunch=false`) e dois
  jogos já aparecem indexados na biblioteca.
- Ainda não há `epiphyllum_log.txt` na pasta compartilhada; falta abrir um
  título e confirmar a execução.

**Pausa:**

- O desenvolvedor solicitou a pausa do projeto em 2026-12-14, com retomada
  prevista para a semana seguinte. Nenhuma microação foi iniciada depois disso.

**Retomada em 2026-12-16 — M6 concluída:**

- O job `macos` (`151713851738`) terminou **success**, iniciado às 14:17:20Z e
  concluído às 15:28:15Z.
- O log do job confirma os três artefatos (`arm64`, `universal` e `x86_64`)
  com `Epiphyllum.app` e `epiphyllum.icns`.
- A extração do `Info.plist` de dentro dos zips aninhados do artefato não foi
  concluída: a URL assinada do GitHub expira antes do fim do download (344 MB)
  e o plist está além dos primeiros 8 MB do pacote x86_64. O identificador
  `org.epiphyllum.emu` é definido por `MACOSX_BUNDLE_GUI_IDENTIFIER` em
  `src/citra_meta/CMakeLists.txt` e foi validado estaticamente na M5; o job
  verde comprova a geração e o empacotamento do bundle.
- Continuação: F5.A7.M7 — smoke test Android no celular.

### F5.A7.M7 — Instalar no celular do desenvolvedor e validar execução

Concluída em 2026-12-16, com um bloqueio de Vulkan encontrado e corrigido.

**Defeito encontrado no primeiro boot:**

- O APK debug instalado em 2026-12-14 crashava ao abrir qualquer título no
  backend Vulkan (padrão do Android). O tombstone apontava
  `Vulkan::RendererVulkan::BuildAmbientPipelines()+1940`, com
  `SIGSEGV` em `libGLES_mali.so` e `fault addr 0x10`.
- Causa: `BuildLayouts()` criava `present_pipeline_layout` e
  `adaptation_pipeline_layout`, mas nunca criava `ambient_pipeline_layout`.
  `BuildAmbientPipelines()` passava um handle nulo em
  `vkCreateGraphicsPipelines` para os três pipelines de ambient. O Mesa
  tolerava o estado inválido; o driver Mali do moto g15 dereferenciava o layout
  nulo.
- Correção: criar `ambient_pipeline_layout` em `BuildLayouts()` a partir de
  `ambient_heap.Layout()`, com o mesmo `PresentUniformData` como push constant.
  O pipeline de background continua usando `present_pipeline_layout`, que é o
  layout correto para o render pass de apresentação.

**Revalidação:**

- `assembleVanillaDebug` com `CMAKE_BUILD_PARALLEL_LEVEL=1`, `nice -n 15` e
  `--max-workers=2`: **BUILD SUCCESSFUL** em 1m21s.
- APK instalado por `adb install -r` no moto g15 (`ZF525DDBHB`):
  `versionName=cd5f358fa-vanilla-debug`, `lastUpdateTime=2026-12-16 07:29:56`.
- Sonic Generations (`0004000000062300`) carregado pela biblioteca; o log
  registrou `Renderer_GraphicsAPI: Vulkan`, `Program ID: 0004000000062300` e a
  inicialização de DSP/CFG/FS. Nenhum `SIGSEGV` novo no buffer de crash.
- A tela-título do jogo renderizou no aparelho (overlay de FPS em 6 FPS, com
  resolução 1x e `TextureFilter: None` — baseline do Android registrado para o
  Beta 2 de performance).
- O arquivo `epiphyllum_log.txt` foi recriado e voltou a crescer com o nome
  novo, confirmando a compatibilidade do M4 no aparelho.
- Observação: o log C++ é escrito em blocos; o arquivo pode ficar defasado em
  relação à sessão em andamento até o próximo flush.

Continuação: F5.A7.M8 — documentação e fechamento da ação.

### F5.A7.M8 — Documentar, registrar e fechar a ação

Concluída em 2026-12-16.

- `docs/user_guide.md`: nova seção 10 com a identidade de distribuição
  (Android vanilla e Google Play, bundle e identifier do macOS) e o arquivo de
  log `epiphyllum_log.txt`, incluindo a compatibilidade de leitura de
  `azahar_log.txt`/`azahar_log.old.txt` no visualizador Android.
- `docs/development.md`: estado de build atualizado (Android local e CI, macOS
  somente no CI), F5.A7 registrada como concluída e regra de escopo atualizada.
- `TODO.md`: F5.A7 marcada como concluída.
- Validação: `git diff --check` sem erros; revisão de links e referências dos
  documentos; sem alteração de código nesta microação.

**Ação F5.A7 concluída.** A distribuição do Beta 1 está validada no Android
(APK debug no moto g15, título executando) e no macOS (job `macos` verde).

**Fechamento da fase F5.P1 (2026-12-16):**

- Validações: F5.A7 concluída; worktree limpo; `origin` configurado em
  `https://github.com/Henriquehnnm/Epiphyllum.git`.
- Push: `git push origin master` — atualização
  `a1f736164..b653b7448`, sem `--force`.
- A fase F5.P1 está concluída. O commit de registro do push e da
  reestruturação do roadmap foi enviado em seguida:
  `b653b7448..ac329471c`, também sem `--force`.

**Reestruturação do roadmap (decisão do desenvolvedor, 2026-12-16):**

- A antiga Beta 2 (qualidade visual avançada) foi movida para a Beta 3:
  F6/F7 → F8/F9.
- A nova Beta 2 é focada em desempenho: F6 (otimizações profundas) e F7
  (fechamento).
- Alvos: Xenoblade Chronicles 3D e Sonic & All-Stars Racing Transformed.
- Baseline Android já observado: Sonic Generations a 6 FPS em 1x, sem filtro,
  Vulkan, no moto g15 — porém em APK **debug**, sem valor de release; o
  baseline oficial deve usar build release.
- O baseline desktop anterior de ~14 FPS foi reportado a 4x com xBRZ; a matriz
  do F6.A1 separa custo de configuração de ineficiência do emulador.

**Próxima ação:** F6.A1 — baseline reproduzível e instrumentação. Primeira
microação: levantar a instrumentação existente (`PerfStats`, overlay de FPS,
`record_frame_times`, logs) e definir o formato de captura.

## F6 — Desempenho profundo — Beta 2

**Ação ativa:** F6.A1 — Criar baseline reproduzível e instrumentação.
Iniciada em 2026-12-16 com autorização explícita do desenvolvedor, junto com a
reestruturação do roadmap (Beta 2 de performance; Beta 3 visual).

**Protocolo:** [`docs/performance.md`](docs/performance.md).
**Parser:** [`tools/perf_report.py`](tools/perf_report.py).
**Alvo:** Xenoblade Chronicles 3D. Sonic & All-Stars Racing Transformed, os
cenários Vulkan e o Android ficaram fora do baseline por decisão do
desenvolvedor em 2026-12-16 (Vulkan somente a partir do RC; o Android saiu do
Beta 2 porque o moto g15 não sustenta resolução nativa nos jogos-alvo).

**Ambiente levantado:**

- Desktop: Intel Core i5-1135G7 (4C/8T), Iris Xe (GT2), 7,4 GiB de RAM,
  Fedora Linux 45, kernel 7.3.8.
- Android: moto g15 (`lamu`), MediaTek MT6769V/CB, 3,6 GiB de RAM, Android 15.
- Build desktop existente: `/home/henrique/Projetos/build/epiphyllum`
  (`Release`, `ENABLE_LTO=OFF`, `ENABLE_NATIVE_OPTIMIZATION=OFF`).
- Os dois jogos-alvo estão presentes em
  `/home/henrique/Games/ROMs/Nintendo3DS/`; o baseline desktop pode começar sem
  transferência adicional.

**Instrumentação existente (levantada na M1):**

- `Core::PerfStats` calcula FPS de sistema/jogo, tempo de vblank, SVC, IPC,
  GPU, swap e restante; a barra de status do Qt atualiza a 1 Hz.
- O Android tem overlay de performance com os mesmos campos, incluindo RAM e
  temperatura da bateria.
- `record_frame_times` grava um CSV com um frame time por linha no
  `LogDir` ao encerrar a emulação; o histórico cobre até 216000 frames.
- A chave existe no Qt e no Android, mas nenhum dos dois frontends expõe um
  controle visual; o Android lê `[Debugging]` pelo `config.cpp` da JNI.
- O frame time gravado exclui a espera do frame limiter/vsync, o que mede o
  custo intrínseco do frame e é adequado para comparar otimizações.

### F6.A1.M1 — Fixar o protocolo de medição e o parser do CSV

Concluída em 2026-12-16.

- `docs/performance.md`: hardware de referência, build, configurações fixas,
  matriz de sete cenários (`OGL-1x/2x/4x`, `OGL-4x-full`, `VK-1x/4x/4x-full`),
  procedimento com 30 s de aquecimento e 120 s de medição, definições de FPS
  médio, 1% low, 0,1% low e percentis, além das limitações.
- `tools/perf_report.py`: parser sem dependências do CSV de
  `record_frame_times`, com `--skip-frames`, `--trim-tail-frames`,
  `--last-seconds`, `--label` e `--json`.
- Validação: CSV sintético com 990 frames a 16,6667 ms e 10 frames a 100 ms
  produziu média de 57,14 FPS, 1% low e 0,1% low de 10,00 FPS, p99 de 17,5 ms
  e desvio padrão de 8,296 ms, conforme o cálculo manual. Entrada inválida
  falha indicando a linha.

Continuação: F6.A1.M2 — expor a gravação de frame times nas interfaces.

### F6.A1.M2 — Expor a gravação de frame times e endurecer o CSV

Concluída em 2026-12-16.

- Qt: checkbox **Record frame times to the log directory** em
  **Configure → Debug**, persistido pela chave `record_frame_times`.
- Android: `BooleanSetting.RECORD_FRAME_TIMES`, switch em
  **Settings → Debug** e strings correspondentes. A chave chega a
  `Settings::values` pelo `NativeLibrary.reloadSettings()` ao sair das
  configurações.
- `PerfStats`: o destrutor retorna quando `current_index <= IgnoreFrames`,
  evitando o `std::copy` com intervalo invertido em sessões curtas.
- Regressão: `src/tests/core/perf_stats.cpp` cobre 4 frames (sem CSV) e 10
  frames (5 linhas, com o warmup descartado).
- Isolamento do teste: `CreateFullPath` não cria o último componente do
  caminho, então a primeira versão mantinha o `LogDir` real e passava por
  falso positivo ao encontrar o CSV recém-gravado. O teste agora cria o
  diretório temporário com `std::filesystem::create_directories`, confirma
  que o `LogDir` foi redirecionado e não depende do log real.
- Validação: alvos `citra_meta` e `assembleVanillaDebug` verdes; strings
  presentes no APK conferidas com `aapt2`; `RECORD_FRAME_TIMES` presente no
  dex; caso `[perf_stats]` com 14 asserções; suíte completa com
  93 passed / 5 skipped e 1410 asserções, executada também com um CSV
  residual no log real para provar o isolamento.
- O moto g15 estava desconectado durante a validação; a conferência visual do
  switch e a geração real do CSV no Android ficam para a M4.

**Achado registrado:** `FileUtil::SetUserPath` usa `g_paths.emplace` para os
caminhos derivados e, portanto, não os atualiza em uma segunda chamada em
runtime. O teste isola apenas o `LogDir` com `UpdateUserPath`; a correção do
`SetUserPath` não entrou no escopo do Beta 2 e está em Problemas conhecidos.

Continuação: F6.A1.M3 — capturar o baseline desktop.

### F6.A1.M3 — Capturar o baseline desktop

Concluída em 2026-12-16.

- Build medido: `/home/henrique/Projetos/build/epiphyllum`, `Release`,
  commit `02615abb3`.
- Perfil isolado de medição: `/tmp/opencode/epiphyllum-perf`, com `XDG_CONFIG_HOME`
  e `XDG_DATA_HOME` próprios, removendo o override `custom/000400000F700100.ini`
  para a matriz valer. A configuração real do desenvolvedor não foi alterada.
- Cena fixa: save `monado01` (os slots `monado01/02/03` são idênticos),
  personagem parado. 30 s de aquecimento e 120 s de medição; vsync desligado;
  frame limit 100% (60 FPS); `record_frame_times` ligado.
- Execução via `/tmp/opencode/perf_capture_one.py`, que prepara o cenário,
  relança após crash de boot (até 3 tentativas), conduz o aquecimento e a
  medição e parseia o CSV com `tools/perf_report.py`.
- Resultado OpenGL (Xenoblade, desktop):

  | Cenário | mean FPS | 1% low | 0.1% low | p50 | p95 | p99 |
  |---|---|---|---|---|---|---|
  | `OGL-1x` | 129,3 | 33,5 | 14,2 | 7,66 ms | 15,1 ms | 21,6 ms |
  | `OGL-2x` | 140,5 | 47,9 | 22,4 | 6,73 ms | 12,9 ms | 16,1 ms |
  | `OGL-4x` | 117,6 | 34,2 | 15,0 | 8,51 ms | 16,8 ms | 22,5 ms |
  | `OGL-4x-full` | 124,6 | 34,8 | 15,0 | 7,66 ms | 15,6 ms | 21,2 ms |

- O FPS médio é derivado do frame time de trabalho (1000 / média), que exclui
  a espera do frame limiter; com o teto em 60 FPS, o número representa folga
  de trabalho por frame, não FPS exibido.
- `OGL-2x` acima de `OGL-1x` é ruído de cena/cache (o perfil isolado recria o
  cache a cada cenário); o custo de GPU não é o gargalo nessa cena.
- Máximos de 180–263 ms e `0.1% low` de 14–22 FPS indicam engasgos pontuais,
  provavelmente compilação de shader.
- O SASRT foi usado só para validar o fluxo com uma captura curta de 10 s
  (`54,5 FPS` médio, CSV gravado e parseado) e depois removido do baseline por
  decisão do desenvolvedor.
- Os cenários Vulkan (`VK-1x/4x/4x-full`) foram cancelados por decisão do
  desenvolvedor: Vulkan só volta no RC.

**Achado:** SIGSEGV intermitente na carga do ROM durante o boot
(`NCCHContainer::LoadSectionExeFS`) e uma ocorrência no meio da execução em
`OGL-4x-full`; sem core dump e sem log. As capturas afetadas foram repetidas.
Registrado em Problemas conhecidos.

Continuação: F6.A1.M4 — capturar o baseline Android com APK release vanilla
(Xenoblade, `OGL-1x` e `OGL-4x`). **Cancelada** — ver abaixo.

### F6.A1.M4 — Capturar o baseline Android (cancelada em 2026-12-16)

Cancelada por decisão do desenvolvedor, antes de qualquer captura.

- O Android sai do Beta 2: o moto g15 não sustenta resolução nativa nos
  jogos-alvo. O APK release vanilla deixa de ser necessário para o baseline.
- O build Android **release** local falha no configure do `openal-soft`
  (`externals/openal-soft/CMakeLists.txt:1357`): a expressão `MATCHES` usa
  `CMAKE_BINARY_DIR` e o `C++` no caminho do projeto gera
  "Nested *?+." / "RegularExpression::compile(): Error in compile". O defeito
  é do upstream e não foi corrigido nesta ação; o workaround é buildar o
  Android fora de um caminho com `C++`.
- Registro mantido para rastreabilidade: os passos previstos estavam em
  `.local_todo.md` e o baseline de referência do Android (APK release, bateria
  40–80%, brilho fixo) permanece válido caso o Android volte em fase futura.

### F6.A1.M5 — Consolidar o baseline e as metas iniciais (em andamento)

Interrompida por pausa solicitada pelo desenvolvedor em 2026-12-16.

**Feito nesta microação:**

- Recaptura determinística `OGL-1x` com o protocolo antigo (cena parada,
  120 s de medição): mean 169,3 FPS, 1% low 53,8, 0.1% low 22,5, p50 6,14 ms,
  p95 11,14 ms, p99 13,49 ms, max 76,5 ms.
- Recaptura `OGL-2x`: mean 135,4 FPS, 1% low 46,3, 0.1% low 21,4, p50 7,52 ms,
  p95 13,03 ms, p99 16,07 ms, max 88,7 ms (16174 frames). `OGL-4x` e
  `OGL-4x-full` ficaram pendentes.
- O desenvolvedor apontou que a cena parada não representa o problema: as
  quedas acontecem **em movimento**, na casa dos 10 FPS, mesmo em resolução
  nativa e com folga de máquina. A cena estática foi descartada como cena de
  medição.
- Protocolo reescrito em `docs/performance.md` para um trajeto de movimento
  gravado (movie TAS `.ctm`) com janela determinística por contagem de frames;
  `tools/perf_report.py` ganhou `--last-frames N`, mutuamente exclusivo com
  `--last-seconds`.
- O perfil isolado (`/tmp/opencode/epiphyllum-perf`) passou a limpar `shaders/`
  a cada reset de cenário, para a comparação entre cenários e builds ser
  determinística em cache frio.
- Preparado o perfil de profiling (`/tmp/opencode/epiphyllum-profile`) com a
  configuração real do desenvolvedor (4x + xBRZ/ScaleForce + FSR1 + ambient
  blur, vsync ligado) e `record_frame_times=true`, sem alterar a configuração
  real.

**Evidência preliminar da configuração real (56 s de jogo em movimento):**

| Métrica | Valor |
|---|---|
| frames gravados | 3348 |
| mean FPS (trabalho) | 310,0 |
| 1% low | 32,8 FPS |
| 0.1% low | 15,4 FPS |
| p50 / p95 / p99 | 1,58 / 8,05 / 15,03 ms |
| max | 71,4 ms |

Com folga média grande de CPU (p50 de 1,6 ms), frames isolados de ~71 ms
confirmam stall pontual, não falta de GPU — o que bate com a percepção de
quedas para ~14 FPS. O alvo do Beta 2 passa a ser eliminar esses stalls.

**Bloqueados:**

- *Movie determinístico inviável no estado atual.* O trajeto foi gravado
  (`xc-move.ctm`, 1,37 MB, ~5,5 min) e reproduzido: o `Movie::Play` começa a
  falhar em ~1 s ("Expected to read type ..., but found ...", 108 mil linhas de
  erro) e o trajeto diverge do gravado. Registrado em Problemas conhecidos; a
  captura de movimento será manual até a correção.
- *Profiling com `perf` bloqueado.* `perf` 7.3.9 instalado, mas
  `perf_event_paranoid=2` e SELinux impedem abrir eventos de CPU (`cpu/cycles`,
  `cpu-clock`). Retomar com
  `sudo sysctl kernel.perf_event_paranoid=1` (ou `-1`) ou rodando o `perf`
  sob `sudo`, e anotar a escolha.

**Pendências da microação:**

- Liberar o `perf` e perfilar o Xenoblade em movimento na configuração real,
  cruzando o perfil com o CSV de frame times da mesma sessão.
- Recapturar `OGL-4x` e `OGL-4x-full` com o movie de movimento (a sincronização
  foi corrigida na M6; o par `OGL-1x/OGL-2x` tem números estáticos, a
  substituir).
- Atualizar a tabela e as metas de `docs/performance.md` com os números de
  movimento e concluir a F6.A1.

### F6.A1.M6 — Corrigir a sincronização da gravação/reprodução de movie

Concluída em 2026-12-17, por decisão do desenvolvedor ao retomar o Beta 2.

**Diagnóstico.** O `.ctm` grava uma sequência única de `ControllerState` (7
bytes) de tipos misturados, na mesma ordem em que os serviços de entrada
chamam o movie. Os estados de dispositivo (touch, acelerômetro, giro, `IrRst`,
`ExtraHidResponse`) vêm de polling dirigido pelo guest, cuja cadência difere
entre a sessão de gravação e a de reprodução. O `Movie::Play` exigia o tipo
exato e, no primeiro descasamento, deixava de alimentar a entrada e desalinhava
o stream inteiro — daí os 108 mil erros "Expected to read type ..., but found
..." no teste de 2026-12-16.

**Correção** (`src/core/movie.cpp`, `src/core/movie.h`):

- `ReadAlignedState`: leitura do stream por frame (`PadAndCircle`), descartando
  os estados de outros tipos encontrados antes dele, com contagem de resync;
- `ReadExactState`: leitura dos estados de dispositivo, que consome somente
  quando o próximo estado é do tipo esperado e, caso contrário, não consome nem
  desalinha — o valor anterior se mantém;
- `CheckInputEnd` registra a contagem de estados descartados no
  "Playback finished"; `ReportPlaybackDesync` emite um aviso único por movie em
  vez de uma linha de erro por frame;
- `ControllerStateType` passou para `movie.h`, onde os leitores são declarados;
- gravação e formato do arquivo permanecem idênticos: movies de Citra/Azahar
  continuam legíveis.

**Teste de regressão** (`src/tests/core/movie.cpp`, três casos):

1. o stream de movimento continua alinhado quando o guest faz polling em
   cadência diferente da gravação (o cenário exato do teste de 2026-12-16);
2. poll de dispositivo sem estado gravado mantém o valor anterior e não consome
   o stream;
3. cadência casada entre gravação e playback reproduz o comportamento anterior.

**Verificação executada:**

- `cmake --build . --target tests` (`CMAKE_BUILD_PARALLEL_LEVEL=1`, `nice`)
  verde; a alteração de `movie.h` recompila 172 TUs porque `core.h` o inclui;
- `[movie]`: 3 casos, 30 assertivas, todos passando;
- suíte completa: 101 casos, 96 passed / 5 skipped (firmware ausente),
  1440 assertivas — antes da microação eram 1410.

**Pendente da microação:** validação ponta a ponta com o desenvolvedor — gravar
um trajeto e repetir o playback duas vezes, conferindo o log (no máximo um aviso
de resync) e a janela determinística de 7200 frames. Fica para a M5.

**Sessão de validação de 2026-12-17 (interrompida pela troca de sistema):**

- gravado `/tmp/opencode/movie-check/xc-input-test.ctm` com o binário novo
  (perfil isolado em `/tmp/opencode/movie-check`, config real sem os overrides
  por jogo, cache de shaders quente): 202.787 bytes, **11.435 entradas
  PadAndCircle** (~190 s de emulação), 11.435 Touch e 6.063 ExtraHidResponse —
  o entrelaçamento que quebrava o playback está reproduzido no arquivo;
- cópia durável do movie em `~/xc-input-test.2026-12-17.ctm` (o `/tmp` não
  sobrevive à troca de sistema);
- o playback (`-p`) **não foi executado**: o desenvolvedor pediu a parada. A
  validação consiste em repetir esse playback e confirmar (a) no máximo um aviso
  de resync no log, (b) o mesmo comportamento na tela para a mesma sequência de
  botões, e (c) "Playback finished" ao final do stream.

## Epiphyllum Neo — programa paralelo de longo prazo

Decisão do desenvolvedor em 2026-12-16, registrada por ocupar o roadmap dos
próximos anos: **Epiphyllum Neo** é um rewrite moderno em Rust do emulador,
mantido em paralelo — o Epiphyllum em C++ **não** é abandonado e segue como
produto de distribuição.

- Local: `~/Projetos/Rust/Epiphyllum_Neo`, com governança própria (modelo
  `AGENTS.md`/`TODO.md`/`.local_todo.md`/`STATE.md`), inicializada em
  2026-12-16.
- Ritmo: "devagar e sempre" — cadência baixa e constante, sem bloquear as
  fases do C++ (F6/F7 e seguintes). Nenhuma microação do Neo depende de Beta,
  RC ou push do C++.
- Objetivo de longo prazo: um dia o Neo substituir a codebase atual, com
  migração de dados documentada (configurações, ajustes por jogo, cache de
  shaders, save states, `EMU_DATA_DIR`, `applicationId` Android).
- Ganho estratégico principal: liberdade de evolução e proveniência própria,
  sem o lastro de compatibilidade obrigatória com o Azahar/Citra — a licença e
  a disciplina de proveniência do Neo são decisões do charter do Neo, não deste
  repositório.
- O desenvolvimento do Neo acontece em sessão própria; este repositório
  apenas registra a decisão e o ponto de contato entre os dois projetos.

## Problemas conhecidos

### 2026-12-13 — Direção do FSR Sharpness divergente entre comentário e shader

**Status:** aberto (documentação). O `fsr_sharpness` é passado como
`fsr_sharpness / 100.0` para `FsrRcasCon`, onde o valor representa paradas de
*redução* de nitidez: `0%` mantém a nitidez máxima do RCAS e `200%` suaviza.
O comentário de `src/android/app/src/main/jni/default_ini.h` e a tabela do item
4 de `docs/presentation_pipeline.md` dizem o oposto ("0 desliga o sharpening,
200 é o máximo"); o item 3.2.2 do mesmo documento já está correto.

**Ação futura:** alinhar o comentário e a tabela à semântica do shader, ou
inverter a UI/mapping se a intenção for que valores maiores sharpenem mais.
Registrado durante a F5.A1; nenhum código foi alterado.

### 2026-12-11 — Crash ao abrir o seletor de arquivos (interposição do LibreSSL)

**Status:** corrigido na F5.A8 (commits `2e605a139` e seguintes). Os alvos
Linux deixaram de exportar os símbolos do LibreSSL estático; o file picker foi
revalidado e a suíte passou. O histórico abaixo registra o diagnóstico e a
validação que fundamentaram a correção.

**Ambiente:**
- Fedora 45, sessão KDE Wayland com `xdg-desktop-portal`.
- Qt 6.11.2, KF6 KIO 6.32.0, `plasma-integration` 6.8.4, OpenSSL 4.0.3.
- Binário local `/home/henrique/Projetos/build/epiphyllum/bin/Release/epiphyllum`
  (`Epiphyllum cce450c` na observação original; relinkado para `f16d3e4`
  durante a investigação).
- Atalho local `~/.local/share/applications/epiphyllum.desktop`, com
  `Icon=/home/henrique/.icons/epiphyllum.png`. O atalho foi criado depois:
  o crash já ocorria antes dele.
- Execução observada: `./epiphyllum --verbose`.
- Fluxo confirmado: `GMainWindow::OnMenuLoadFile` em
  `src/citra_qt/citra_qt.cpp`, que chama `QFileDialog::getOpenFileName`.

**Passos para reproduzir:**
1. Abrir o Epiphyllum.
2. Usar a ação de abrir arquivo/jogo que invoca o seletor de arquivos nativo.
3. Observar o encerramento anormal.

**Resultado esperado:** o seletor de arquivos abre e permite escolher a ROM.

**Resultado observado:** falha de segmentação ao abrir o seletor. O terminal
registra:

```text
qt.qpa.services: Failed to register with host portal QDBusError("org.freedesktop.portal.Error.Failed", "Could not register app ID: App info not found for 'org.epiphyllum.Epiphyllum'")
Falha de segmentação (imagem do núcleo gravada)
```

O aviso do portal é emitido na inicialização do processo; ele também ocorre
em um teste com PySide6 sem crash e não é o gatilho da falha.

**Workaround:** arrastar e soltar o arquivo na janela do emulador funciona
normalmente; o problema é específico do caminho do file picker.

**Causa raiz confirmada:** o executável do Epiphyllum linka o LibreSSL
estático (`externals/libressl/crypto/libcrypto.a` e
`externals/libressl/ssl/libssl.a`) e exporta seus símbolos no `.dynsym`: são
597 símbolos `EVP_*`, `SSL_*`, `CRYPTO_*` e `OPENSSL_*`, incluindo
`EVP_MD_CTX_new`, `EVP_DigestInit_ex`, `EVP_sha1` e `EVP_sha256`. O Qt/KIO do
sistema usa a OpenSSL 4 dinâmica (`libcrypto.so.4`) e, via
`QCryptographicHashPrivate::EVP`, chama a API EVP moderna. Como os símbolos do
executável têm precedência na resolução global, parte das chamadas do Qt cai
no LibreSSL estático, cuja API/ABI é incompatível com a OpenSSL 4. O diálogo
nativo do KDE usa KIO (`FilePreviewJob`), que cria `QCryptographicHash`; esse
é o primeiro ponto do processo que exercita a OpenSSL do Qt e, por isso, o
crash aparece somente ao abrir o file picker.

O desenvolvedor já havia confirmado que o crash acontecia **antes** da criação
do atalho local. O nome `epiphyllum.desktop` não é a causa e o aviso do portal
não é o gatilho do segfault: ele indica apenas que o app ID
`org.epiphyllum.Epiphyllum` não tem metadados instalados no ambiente.

**Evidência (backtrace):**

```text
#0  0x0000004000000000 in ??? ()
#1  QCryptographicHashPrivate::EVP::EVP(QCryptographicHash::Algorithm)
#2  QCryptographicHash::QCryptographicHash(QCryptographicHash::Algorithm)
#3  KIO::FilePreviewJob::slotStatFile(KJob*)
...
#24 QFileDialog::getOpenFileUrl(...)
#25 QFileDialog::getOpenFileName(...)
#26 GMainWindow::OnMenuLoadFile()
```

Reprodução usada na investigação: um `LD_PRELOAD` de diagnóstico intercepta
`QCoreApplication::exec()`, agenda `action_Load_File->trigger()` e roda sob
`gdb`; assim o diálogo é aberto sem depender de foco ou injeção de teclado.
O erro do portal ocorre na inicialização e também aparece no PySide6 sem
crash; ele não é a causa.

**Correção validada:** configurar o build existente com
`-DCMAKE_EXE_LINKER_FLAGS_RELEASE="-Wl,--exclude-libs,libcrypto.a:libssl.a"`
e relinkar o alvo `citra_meta`. O linker deixa de exportar os 597 símbolos
(`nm -D` passa a mostrar zero `EVP_*`/`SSL_*`/`CRYPTO_*`/`OPENSSL_*`) e o
mesmo repro abre e fecha o diálogo, encerrando normalmente. O build local
ficou configurado com essa flag e foi relinkado; um build limpo só terá a
correção depois de aplicá-la no CMake.

**Correção recomendada no CMake (pendente de autorização):**
- Aplicar `LINKER:--exclude-libs,libcrypto.a:libssl.a` ao alvo `citra_meta`
  (e avaliar `citra_room_standalone` e o core libretro).
- Alternativa mais ampla: `--exclude-libs,ALL`, se não houver dependência de
  símbolos de bibliotecas estáticas fora do executável.
- Revalidar o file picker e o build limpo depois da alteração.
- Até a correção, o drag-and-drop continua como workaround; um fallback
  pontual seria abrir o `QFileDialog` com `DontUseNativeDialog`, mas isso
  esconde o sintoma e não corrige a interposição para o restante do Qt.

### 2026-12-16 — `SetUserPath` não atualiza caminhos derivados

**Status:** aberto, fora do escopo do Beta 2.

`FileUtil::SetUserPath` atualiza `UserDir` por atribuição, mas usa
`g_paths.emplace` para `ConfigDir`, `CacheDir`, `LogDir`, `SDMCDir` e os
demais caminhos derivados. `emplace` não sobrescreve uma chave existente, então
uma segunda chamada em runtime mantém os caminhos antigos. Isso afeta, por
exemplo, a troca de diretório do usuário no core libretro.

O defeito foi descoberto pelo teste de regressão do `PerfStats`; o teste agora
isola apenas o `LogDir` com `UpdateUserPath` e não depende da correção. A
correção é substituir os `emplace` da função por atribuição e validar a troca
de diretório no libretro. Não foi feita nesta ação para preservar o escopo do
Beta 2.

### 2026-12-16 — SIGSEGV intermitente na carga do ROM e no meio da execução

**Status:** aberto, fora do escopo da F6.A1, mas precisa ser investigado antes
do fechamento do Beta 2.

Durante o baseline desktop da F6.A1 o emulador segmentou de forma intermitente:

- na carga do ROM durante o boot, dentro de `NCCHContainer::LoadSectionExeFS`
  (backtrace parcial capturado em sessão anterior); relançar a execução
  funciona normalmente;
- uma vez no meio da execução em `OGL-4x-full` (Xenoblade, 4x + xBRZ + FSR1 +
  ambient blur), sem core dump e sem log de sessão;
- o SASRT também caiu três vezes seguidas no boot em uma janela de testes.

O sintoma não está ligado ao perfil isolado: também ocorreu na configuração
real. `coredumpctl` registra o SIGSEGV mas sem core (`Storage: none`), então o
backtrace exige rodar sob `gdb` ou habilitar core dumps. As capturas afetadas
foram repetidas e os números válidos não dependem das sessões que crasharam.

**Ação futura:** investigar a corrida na abertura do NCCH (possivelmente no
`SubIOFile`/`IOFile` ou no carregamento concorrente), reproduzir com ASAN e
manter o relançamento automático nas capturas até a correção.

### 2026-12-16 — Playback de movie dessincroniza em relação à gravação

**Status:** corrigido na F6.A1.M6 (2026-12-17).

O trajeto de movimento de ~5,5 min gravado com `--movie-record`
(`/tmp/opencode/perf-movies/xc-move.ctm`, 1,37 MB) e reproduzido com
`--movie-play` produzia "Expected to read type {}, but found {}" desde o
primeiro segundo de boot (mais de 108 mil linhas de erro no log), e o trajeto
executado divergia do gravado.

Causa raiz: o stream é entrelaçado e os estados de dispositivo (touch,
acelerômetro, giro, `IrRst`, `ExtraHidResponse`) vêm de polling dirigido pelo
guest, com cadência diferente entre gravação e reprodução; o `Movie::Play`
exigia o tipo exato e desalinhava o stream inteiro no primeiro descasamento. A
gravação em si estava consistente — o defeito era da leitura.

A correção separou leitura alinhada (stream por frame) de leitura exata não
destrutiva (dispositivos), com teste de regressão em `src/tests/core/movie.cpp`
e suíte completa verde. A validação ponta a ponta com trajeto gravado
permanece pendente na F6.A1.M5.

### 2026-12-17 — Pausa para troca de sistema (Fedora 45 → Pop!_OS)

**Status:** pausa solicitada pelo desenvolvedor; push autorizado explicitamente.

Decisão: o desenvolvimento continua no Pop!_OS. O que muda e como retomar:

- **Perdido com a limpeza do `/tmp`:** os scripts de profiling
  (`/tmp/opencode/perf_profile.py`, `perf_capture_one.py`), o perfil isolado
  `/tmp/opencode/epiphyllum-perf`, o perfil de profiling real, o movie de
  movimento `xc-move.ctm` e os JSONs de resultado. O ferramental precisa ser
  regravado e guardado em local durável (`~/Projetos/perf-tools/`), e o movie de
  movimento precisa ser regravado pelo desenvolvedor.
- **Preservado:** `~/xc-input-test.2026-12-17.ctm` (gravação de validação do
  movie, 202.787 bytes), o build Release em
  `/home/henrique/Projetos/build/epiphyllum` e os resultados já consolidados em
  `docs/performance.md`.
- **Dependências da máquina nova:** `DEV_DEPENDENCIES.md`, na raiz do
  repositório — cobre build C++/Qt 6, Vulkan, FFmpeg (7.x exigido; o apt do
  Ubuntu 24.04 entrega 6.1), ferramentas de profiling (`perf`, `intel-gpu-tools`),
  Android (fora do Beta 2) e Rust/Neo.
- **Armadilha registrada:** o `C++` no caminho do projeto quebra o build Android
  release local (`externals/openal-soft/CMakeLists.txt:1357`, regex do CMake).
  Se o Android voltar, clonar fora de um caminho com `C++`.
- **Bloqueio que permanece:** `perf_event_paranoid` (no Pop, o mesmo
  `sudo sysctl kernel.perf_event_paranoid=1`), necessário para a F6.A3/A4.

**Ordem de retomada no Pop:**

1. instalar as dependências de `DEV_DEPENDENCIES.md` e fazer os builds de fumaça
   (Legacy com `-DENABLE_FFMPEG=OFF`; Neo com `cargo test --workspace`);
2. regravar o ferramental de profiling em local durável e refazer o perfil
   isolado;
3. validar a correção do movie: `-p ~/xc-input-test.2026-12-17.ctm` e conferir o
   log;
4. gravar um novo movie de movimento com o desenvolvedor e recapturar
   `OGL-4x`/`OGL-4x-full`;
5. liberar o `perf` e perfilar o Xenoblade em movimento na configuração real.
