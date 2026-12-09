# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A3 — Documentar o pipeline de apresentação e filtros
- Microação: F0.A3.M5 — Validar e concluir a ação
- Branch: `master`
- Upstream: `origin/master`
- Situação: ação F0.A3 concluída; aguardando confirmação do desenvolvedor

## Progresso

- Última microação concluída: F0.A3.M5
- Última ação concluída: F0.A3 — Documentar o pipeline de apresentação e filtros
- Última fase concluída e enviada: nenhuma
- Ação ativa: nenhuma; F0.A3 concluída aguardando confirmação
- Próxima ação: F0.A4 — Registrar o baseline de build e testes, após confirmação

## Estado técnico

- O repositório foi analisado como uma base Azahar/Citra.
- O pipeline gráfico usa renderers OpenGL, Vulkan e software.
- A apresentação OpenGL usa mailbox e fences entre as threads de renderização
  e apresentação.
- A apresentação Vulkan usa `PresentWindow`, `Scheduler`, fences, semáforos e
  frames em voo.
- O filtro atual `filter_mode` é booleano, tem default `true` e seleciona
  nearest ou linear durante a composição das telas do 3DS. Ele também aparece
  no blit final de apresentação Vulkan, que deverá ser ajustado para não
  reaplicar o filtro.
- O blit final OpenGL usa `GL_LINEAR` de forma independente de `filter_mode`.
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
- `.local_todo.md`: contém as microações concluídas de F0.A3; será reescrito
  para a próxima ação após a confirmação do desenvolvedor.
- `TODO.md`: F0.A1, F0.A2 e F0.A3 concluídas; F0.A4 pendente.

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
| F0.A3.M5 | Validação final e conclusão da ação | este commit |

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

## Validações desta microação

- `docs/presentation_pipeline.md` revisado integralmente contra o código.
- Numeração corrigida: havia dois "## 5"; as seções agora vão de 1 a 10, com
  subseções consistentes.
- Símbolos e arquivos conferidos: `RendererOpenGL::SwapBuffers`,
  `PrepareRendertarget`, `RenderScreenshot`, `RenderToMailbox`, `DrawScreens`,
  `DrawSingleScreen`, `DrawSingleScreenStereo`, `ReloadShader`, `TryPresent`,
  `ConfigureFramebufferTexture`, `LoadFBToScreenInfo`, `DrawTopScreen`,
  `DrawBottomScreen`, `FrameDumperOpenGL`, `OGLVideoDumpingMailbox`,
  `RendererVulkan::SwapBuffers`, `PrepareRendertarget`, `PrepareDraw`,
  `DrawScreens`, `RenderToWindow`, `CompileShaders`, `ReloadPipeline`,
  `DrawCursor`, `LimitFramesAheadOfGpu`, `FillScreen`,
  `TryRenderScreenshotWithHostMemory`, `RenderScreenshotWithStagingCopy`,
  `PresentWindow::Present`, `PresentThread`, `CopyToSwapchain`,
  `RendererSoftware::SwapBuffers`, `PrepareRenderTarget`,
  `LoadFBToScreenInfo`, `TryPresent`, `RendererSettings::screenshot_requested`,
  `FrameLayoutFromResolutionScale`, `GRenderWindow::LoadFramebuffer`,
  `QImage::scaled` e o `blit_screen` do libretro.
- Os valores de `TextureFilter` (`NoFilter`, `Anime4K`, `Bicubic`,
  `ScaleForce`, `xBRZ`, `MMPX`), `TextureSampling` (`GameControlled`,
  `NearestNeighbor`, `Linear`) e os defaults de `texture_filter`,
  `texture_sampling`, `filter_mode`, `pp_shader_name` e
  `anaglyph_shader_name` foram confirmados.
- `FrameDumperOpenGL::PresentLoop` foi confirmado: espera `render_fence` com
  `glWaitSync`, lê para PBO e entrega ao `VideoDumper`.
- A ausência de `PrepareVideoDumping` em Vulkan/software e a ausência de
  consumo de screenshot no renderer software foram confirmadas.
- `git diff --check` foi executado sem encontrar erros.
- A F0.A3 foi marcada como concluída no `TODO.md`.
- O commit contém exclusivamente o documento, `TODO.md`, `STATE.md` e
  `.local_todo.md`.

## Pendências e riscos

- A F0.A3 está concluída; a F0.A4 (baseline de build e testes) depende da
  confirmação do desenvolvedor antes de iniciar.
- A F0.A4 deve executar as validações disponíveis neste ambiente e registrar
  explicitamente o que depender de GPU ou de CI.
- As traduções em `dist/languages/` não serão editadas manualmente; a
  identidade nelas permanece sob o fluxo do Transifex.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A ação F0.A3 foi concluída e validada. A execução está parada aguardando a
confirmação do desenvolvedor, conforme o workflow. Nenhum trabalho da F0.A4
foi iniciado.

## Próxima ação

**F0.A4 — Registrar o baseline de build e testes**, somente após a
confirmação do desenvolvedor.

Ao iniciar essa ação:

1. Reescrever `.local_todo.md` do zero com as microações da F0.A4.
2. Registrar a ação e a primeira microação em `STATE.md`.
3. Confirmar o build desktop disponível no ambiente.
4. Executar a suíte de testes existente e registrar o resultado.
5. Documentar limitações de GPU/CI e comandos reproduzíveis.
