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
- Situação: M4 concluída; ação F0.A3 em execução; prosseguindo para M5

## Progresso

- Última microação concluída: F0.A3.M4
- Última ação concluída: F0.A2 — Renomear a identidade documental
- Última fase concluída e enviada: nenhuma
- Ação ativa: F0.A3 — Documentar o pipeline de apresentação e filtros
- Próxima microação: F0.A3.M5 — Validar e concluir a ação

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
- `.local_todo.md`: reescrito nesta ação para as microações de F0.A3.
- `TODO.md`: F0.A1 e F0.A2 concluídas; F0.A3 ativa.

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
| F0.A3.M4 | Software, captura e transporte final | este commit |

## Resultado da ação F0.A2

- README, documentação secundária e templates do GitHub apresentam
  Epiphyllum Emulator.
- URLs, traduções, licenças, identificadores funcionais e atribuições de
  proveniência foram preservados.
- A referência legal à AI Policy do Azahar permaneceu no template de PR.

## Ação em execução: F0.A3

**Objetivo:** documentar a ordem real do pipeline de apresentação e separar
as etapas de filtragem, preparando a implementação de F2 e F3 sem ambiguidade.

### Escopo documental

- Criar `docs/presentation_pipeline.md`.
- Registrar a ordem: surface → filtro de adaptação por tela/olho → composição
  → pós-processamento → captura/dumping → mailbox/swapchain.
- Distinguir `TextureFilter`, filtro de adaptação de janela, pós-processamento
  e `TextureSampling`.
- Identificar os pontos de integração OpenGL, Vulkan e software.
- Registrar a dupla aplicação atual no transporte final e as invariantes que
  a implementação futura deve respeitar.

### Microações

- [x] F0.A3.M1 — Visão geral e taxonomia dos filtros.
- [x] F0.A3.M2 — Backend OpenGL documentado.
- [x] F0.A3.M3 — Backend Vulkan documentado.
- [x] F0.A3.M4 — Software, captura e transporte final documentados.
- [ ] F0.A3.M5 — Validação final e conclusão da ação.
- [ ] F0.A3.M5 — Validação final e conclusão da ação.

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

- A seção de software documenta `SwapBuffers`, `PrepareRenderTarget`,
  `LoadFBToScreenInfo`, `TryPresent` vazio e o consumo de `ScreenInfo` pelo
  Qt (`LoadFramebuffer`, `QImage::scaled`) e pelo libretro (`blit_screen`).
- A seção de captura documenta `RenderScreenshot` nos dois backends
  acelerados, `FrameLayoutFromResolutionScale`, `FrameDumperOpenGL` e
  `PresentLoop`.
- `RendererSettings::screenshot_requested`, a ausência de
  `PrepareVideoDumping` em Vulkan/software e a ausência de consumo de
  screenshot no renderer software foram confirmadas no código.
- A seção de transporte final registra a dupla filtragem atual (OpenGL com
  `GL_LINEAR`, Vulkan com `filter_mode` no `blitImage`) e a tabela de
  invariantes para a implementação.

## Pendências e riscos

- `docs/presentation_pipeline.md` está completo em conteúdo; falta apenas a
  validação final da ação (coerência interna, referências e marcação no
  `TODO.md`) na F0.A3.M5.
- As traduções em `dist/languages/` não serão editadas manualmente; a
  identidade nelas permanece sob o fluxo do Transifex.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A microação F0.A3.M4 foi concluída. A ação F0.A3 permanece em execução e
segue automaticamente para F0.A3.M5, sem parada para confirmação.

## Próxima microação

**F0.A3.M5 — Validar e concluir a ação.**

Ao concluir essa microação:

1. Revisar o documento completo contra o código, os links internos e a
   nomenclatura real.
2. Executar `git diff --check` e conferir o conteúdo do commit.
3. Marcar F0.A3 como concluída no `TODO.md`.
4. Atualizar `STATE.md` com o resultado da ação e o ponto de parada para
   confirmação do desenvolvedor.
5. Commitar e parar para confirmação, conforme o workflow.
