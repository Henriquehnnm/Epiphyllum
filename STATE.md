# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A1 — Inicializar governança
- Microação: F0.A1.M3 — Revisar e concluir a ação F0.A1
- Branch: `master`
- Upstream: `origin/master`
- Situação: microação e ação concluídas; aguardando confirmação do desenvolvedor

## Progresso

- Última microação concluída: F0.A1.M3
- Última ação concluída: F0.A1 — Inicializar governança
- Última fase concluída e enviada: nenhuma
- Próxima microação planejada: nenhuma; após confirmação, iniciar F0.A2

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

- `AGENTS.md`: criado em F0.A1.M1 e revisado em F0.A1.M3.
- `STATE.md`: criado em F0.A1.M1 e atualizado em F0.A1.M2 e F0.A1.M3.
- `.local_todo.md`: criado em F0.A1.M1 e atualizado em F0.A1.M2 e F0.A1.M3.
- `TODO.md`: criado em F0.A1.M2, revisado e com F0.A1 marcada em F0.A1.M3.

## Histórico da ação F0.A1

| Microação | Resultado | Commit |
|---|---|---|
| F0.A1.M1 | Criação de `AGENTS.md`, `STATE.md` e `.local_todo.md` | `42f709b09` |
| F0.A1.M2 | Criação de `TODO.md` com 6 fases e 29 ações | `dcfe98086` |
| F0.A1.M3 | Revisão final e conclusão da ação | commit atual (`docs: finalize project governance bootstrap`) |

## Alterações preexistentes do usuário

- `AI-POLICY.md` está deletado no worktree antes do início da implementação.
- A exclusão não foi restaurada, modificada, descartada nem incluída nos
  commits desta ação.
- Não usar staging em massa que capture essa exclusão.

## Decisões registradas

1. A hierarquia de execução será Fases → Ações → Microações.
2. Existe apenas uma ação ativa por vez.
3. `.local_todo.md` será reescrito do zero a cada nova ação.
4. Cada microação terá commit próprio e parada para confirmação explícita do
   desenvolvedor.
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

## Validações desta microação

- `git status --short --branch`: confirma apenas a exclusão preexistente de
  `AI-POLICY.md` antes da revisão.
- A sequência de ações F0–F5 foi conferida por comparação direta: 29 ações na
  ordem esperada.
- `grep -nE '\bM[0-9]+\b' TODO.md` não encontrou microações no roadmap.
- Os caminhos citados em `AGENTS.md` foram verificados. O arquivo
  `src/common/setting_keys.h` não existe no worktree porque é gerado no build.
- `git diff --check` foi executado sem encontrar erros.
- A revisão ajustou concordâncias e terminologia em `AGENTS.md` e a regra de
  fechamento de fase no `TODO.md`.
- A microação não altera código executável e não exige build ou testes
  automatizados.
- O commit contém exclusivamente `AGENTS.md`, `TODO.md`, `STATE.md` e
  `.local_todo.md`.

## Pendências e riscos

- A ação F0.A1 está concluída; a próxima ação F0.A2 só pode começar após
  confirmação explícita do desenvolvedor.
- O README ainda usa a identidade Azahar; a renomeação documental será feita
  em F0.A2.
- A fase F0 permanece aberta com F0.A2, F0.A3 e F0.A4 pendentes.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A microação F0.A1.M3 e a ação F0.A1 foram concluídas. O próximo passo, ainda
não iniciado, é iniciar a ação F0.A2 após confirmação do desenvolvedor.

## Próxima etapa

Não há microação pendente na ação F0.A1. Após a confirmação do desenvolvedor:

1. Reescrever `.local_todo.md` do zero para a ação
   F0.A2 — Renomear a identidade documental para Epiphyllum Emulator.
2. Registrar em `STATE.md` a ação F0.A2 e sua primeira microação.
3. Iniciar F0.A2 somente após autorização explícita.
