# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A2 — Renomear a identidade documental para Epiphyllum Emulator
- Microação: F0.A2.M5 — Validar e concluir a ação
- Branch: `master`
- Upstream: `origin/master`
- Situação: ação F0.A2 concluída; aguardando confirmação do desenvolvedor

## Progresso

- Última microação concluída: F0.A2.M5
- Última ação concluída: F0.A2 — Renomear a identidade documental
- Última fase concluída e enviada: nenhuma
- Próxima ação planejada: F0.A3 — Documentar o pipeline de apresentação e filtros
- Ação F0.A3: não iniciada; depende de confirmação do desenvolvedor

## Estado técnico

- O repositório foi analisado como uma base Azahar/Citra.
- O pipeline gráfico usa renderers OpenGL, Vulkan e software.
- A apresentação OpenGL usa mailbox e fences entre as threads de renderização
  e apresentação.
- A apresentação Vulkan usa `PresentWindow`, `Scheduler`, fences, semáforos e
  frames em voo.
- O filtro atual `filter_mode` é booleano, tem default `true` e seleciona
  nearest ou linear durante a composição das telas do 3DS. Ele também aparece
  no blit final de apresentação, que deverá ser ajustado para não reaplicar o
  filtro.
- `TextureFilter`, `WindowAdaptationFilter` e pós-processamento são etapas
  distintas.
- A implementação planejada usa AMD FSR 1 espacial, com passes EASU e RCAS.
- O filtro será aplicado por tela/olho do 3DS antes da composição final.
- Bilinear permanece o default para preservar o comportamento atual.
- A renomeação para Epiphyllum será apenas documental.

## Arquivos de governança

- `AGENTS.md`: criado em F0.A1.M1, revisado em F0.A1.M3 e atualizado em
  F0.A2.M2 com o workflow de parada por ação.
- `STATE.md`: criado em F0.A1.M1 e atualizado nas microações seguintes.
- `.local_todo.md`: reescrito nesta ação para as microações de F0.A2, todas
  concluídas.
- `TODO.md`: F0.A1 e F0.A2 concluídas; F0.A3 pendente.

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
| F0.A2.M5 | Validação final e conclusão da ação | este commit |

## Ação concluída: F0.A2

**Objetivo:** apresentar a documentação como Epiphyllum Emulator, preservando
proveniência, atribuições legais e identificadores funcionais.

### Progresso da ação

- [x] F0.A2.M1 — README principal atualizado.
- [x] F0.A2.M2 — Workflow de parada atualizado no `AGENTS.md`.
- [x] F0.A2.M3 — Documentação secundária atualizada.
- [x] F0.A2.M4 — Templates de contribuição atualizados.
- [x] F0.A2.M5 — Validação final e conclusão da ação.

### Arquivos atualizados

- `README.md`.
- `AGENTS.md`, para o novo workflow de parada.
- `tools/README.md`.
- `dist/scripting/freecam/README.md`.
- `.github/ISSUE_TEMPLATE/*.yml`.
- `.github/PULL_REQUEST_TEMPLATE.md`, apenas na identidade do projeto.

### Arquivos e elementos preservados

- `dist/languages/*.ts` e `dist/languages/README.md`: traduções e integração
  com o Transifex.
- `LICENSE*`, `misc/licenses/` e cabeçalhos históricos de copyright.
- Nomes de binários, pacotes Android, IDs Flatpak, arquivos `.desktop`,
  scripts Python, workflows, alvos CMake e demais identificadores funcionais.
- URLs de releases, wiki, badges, Transifex, Discord, Flathub e Play Store.
- O link e a referência à AI Policy do Azahar no template de PR.

### Decisão editorial

- O README principal usará um título textual `Epiphyllum Emulator` em vez de
  reapresentar o logo Azahar como identidade do projeto.
- A linhagem será preservada com a frase de atribuição a Azahar e Citra.
- O template de PR manterá a referência legal à AI Policy do Azahar porque o
  arquivo local `AI-POLICY.md` está excluído por trabalho preexistente do
  usuário.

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

## Validações desta microação

- Todos os arquivos alterados pela ação são documentais ou de governança;
  nenhum arquivo de código, tradução, licença ou build foi alterado.
- Os conjuntos de URLs de todos os sete arquivos atualizados foram comparados
  com o estado anterior à ação e permaneceram idênticos.
- As ocorrências restantes de Azahar estão limitadas a atribuição de
  proveniência, URLs/IDs funcionais, logo de atribuição, referência legal à
  AI Policy e registros históricos da governança.
- Identificadores funcionais como `azahar.AppImage`,
  `azahar-wayland.AppImage`, `org.azahar_emu.Azahar`,
  `io.github.lime3ds.android`, `azahar_freecam.py` e
  `opensauce04/azahar-build-environment:latest` foram preservados.
- Os arquivos YAML dos templates foram carregados com `yaml.safe_load` sem
  erros.
- `git diff --check` foi executado sem encontrar erros.
- F0.A2 foi marcada como concluída no `TODO.md`.
- A exclusão preexistente de `AI-POLICY.md` permaneceu fora de todos os
  commits da ação.

## Pendências e riscos

- A ação F0.A2 está concluída; a próxima ação F0.A3 depende de confirmação
  explícita do desenvolvedor.
- As traduções em `dist/languages/` não serão editadas manualmente; a
  identidade nelas permanece sob o fluxo do Transifex.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A ação F0.A2 está concluída e commitada. A execução está interrompida para
confirmação do desenvolvedor, conforme o workflow vigente.

## Próxima ação

**F0.A3 — Documentar o pipeline de apresentação e filtros.**

A ação não foi iniciada. Após a confirmação do desenvolvedor:

1. Reescrever `.local_todo.md` do zero com as microações de F0.A3.
2. Registrar F0.A3 e a primeira microação em `STATE.md`.
3. Documentar a ordem surface → filtro → composição → pós-processamento →
   mailbox/swapchain, os três tipos de filtro e os pontos de integração
   OpenGL, Vulkan e software.
