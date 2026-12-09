# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A2 — Renomear a identidade documental para Epiphyllum Emulator
- Microação: F0.A2.M4 — Atualizar os templates de contribuição
- Branch: `master`
- Upstream: `origin/master`
- Situação: microação concluída; ação F0.A2 em execução; prosseguindo para M5

## Progresso

- Última microação concluída: F0.A2.M4
- Última ação concluída: F0.A1 — Inicializar governança
- Última fase concluída e enviada: nenhuma
- Próxima microação planejada: F0.A2.M5 — Validar e concluir a ação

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
- `.local_todo.md`: reescrito nesta ação para as microações de F0.A2.
- `TODO.md`: F0.A1 concluída; F0.A2 ativa.

## Histórico da ação F0.A1

| Microação | Resultado | Commit |
|---|---|---|
| F0.A1.M1 | Criação de `AGENTS.md`, `STATE.md` e `.local_todo.md` | `42f709b09` |
| F0.A1.M2 | Criação de `TODO.md` com 6 fases e 29 ações | `dcfe98086` |
| F0.A1.M3 | Revisão final e conclusão da ação | `3b062e68d` |

## Ação em execução: F0.A2

**Objetivo:** apresentar a documentação como Epiphyllum Emulator, preservando
proveniência, atribuições legais e identificadores funcionais.

### Progresso da ação

- [x] F0.A2.M1 — README principal atualizado.
- [x] F0.A2.M2 — Workflow de parada atualizado no `AGENTS.md`.
- [x] F0.A2.M3 — Documentação secundária atualizada.
- [x] F0.A2.M4 — Templates de contribuição atualizados.
- [ ] F0.A2.M5 — Validação final e conclusão.

### Arquivos que serão atualizados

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

- Os templates de issue e o template de PR apresentam Epiphyllum Emulator na
  prosa e no nome do link de Discord.
- O link e a referência legal à AI Policy do Azahar foram preservados em
  `.github/PULL_REQUEST_TEMPLATE.md`.
- A URL do Discord permaneceu inalterada.
- Os quatro arquivos YAML de `.github/ISSUE_TEMPLATE/` foram carregados com
  `yaml.safe_load` sem erros.
- `git diff --check` foi executado sem encontrar erros.
- O commit contém exclusivamente os templates do GitHub, `STATE.md` e
  `.local_todo.md`.

## Pendências e riscos

- O README principal, a documentação secundária e os templates do GitHub
  foram atualizados; falta apenas a validação final de F0.A2.
- As traduções em `dist/languages/` não serão editadas manualmente; a
  identidade nelas permanece sob o fluxo do Transifex.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A microação F0.A2.M4 foi concluída. A ação F0.A2 permanece em execução e
segue automaticamente para F0.A2.M5, sem parada para confirmação.

## Próxima microação

**F0.A2.M5 — Validar a renomeação documental e concluir a ação.**

Ao concluir essa microação:

1. Inventariar as ocorrências restantes de Azahar na documentação e confirmar
   que são apenas atribuição, proveniência, URLs, IDs ou nomes funcionais.
2. Confirmar que nenhum link, tradução, licença ou identificador funcional
   foi alterado.
3. Marcar F0.A2 como concluída no `TODO.md`.
4. Atualizar `STATE.md` e `.local_todo.md`, commitar e parar para confirmação
   do desenvolvedor.
