# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A1 — Inicializar governança
- Microação: F0.A1.M2 — Criar TODO.md com o roadmap macro
- Branch: `master`
- Upstream: `origin/master`
- Situação: microação concluída; aguardando confirmação do desenvolvedor

## Progresso

- Última microação concluída: F0.A1.M2
- Última ação concluída: nenhuma
- Última fase concluída e enviada: nenhuma
- Próxima microação planejada: F0.A1.M3 — Revisar e concluir a governança

## Estado técnico

- O repositório foi analisado como uma base Azahar/Citra.
- O pipeline gráfico usa renderers OpenGL, Vulkan e software.
- A apresentação OpenGL usa mailbox e fences entre as threads de renderização
  e apresentação.
- A apresentação Vulkan usa `PresentWindow`, `Scheduler`, fences, semáforos e
  frames em voo.
- O filtro atual `filter_mode` é booleano e seleciona nearest ou linear durante
  a composição das telas do 3DS.
- `TextureFilter`, `WindowAdaptationFilter` e pós-processamento são etapas
  distintas.
- A implementação planejada usa AMD FSR 1 espacial, com passes EASU e RCAS.
- O filtro será aplicado por tela/olho do 3DS antes da composição final.
- Bilinear permanece o default para preservar o comportamento atual.
- A renomeação para Epiphyllum será apenas documental.

## Arquivos de governança

- `AGENTS.md`: criado em F0.A1.M1.
- `STATE.md`: criado em F0.A1.M1 e atualizado nesta microação.
- `.local_todo.md`: criado em F0.A1.M1 e atualizado nesta microação.
- `TODO.md`: criado nesta microação com 29 ações em 6 fases.

## Alterações preexistentes do usuário

- `AI-POLICY.md` está deletado no worktree antes do início da implementação.
- A exclusão não foi restaurada, modificada, descartada nem incluída nos
  commits desta microação.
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

## Validações desta microação

- `git status --short --branch`: confirma apenas a exclusão preexistente de
  `AI-POLICY.md` antes da criação do roadmap.
- `TODO.md` contém 29 ações distribuídas em 6 fases.
- `grep -nE '\bM[0-9]+\b' TODO.md` não encontrou microações no roadmap.
- `git diff --check` foi executado sem encontrar erros.
- A microação não altera código executável e não exige build ou testes
  automatizados.
- O commit contém exclusivamente `TODO.md`, `STATE.md` e `.local_todo.md`.

## Pendências e riscos

- `TODO.md` foi criado, mas a revisão final dos quatro documentos ainda será
  feita em F0.A1.M3 antes de a ação ser encerrada.
- A numeração e a cobertura das fases precisam ser confirmadas na revisão
  final.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A microação F0.A1.M2 foi concluída. O próximo passo autorizado pelo roadmap,
ainda não iniciado, é revisar os quatro documentos de governança e concluir a
ação F0.A1 na microação F0.A1.M3.

## Próxima microação

**F0.A1.M3 — Revisar os quatro documentos e concluir a ação F0.A1.**

Ao iniciar essa microação:

1. Revisar a consistência entre `AGENTS.md`, `TODO.md`, `.local_todo.md` e
   `STATE.md`.
2. Confirmar cobertura das fases, numeração, referências cruzadas e regras de
   commit/push.
3. Marcar F0.A1 como concluída em `TODO.md` somente se a revisão passar.
4. Atualizar `STATE.md`, commitar e parar para confirmação do desenvolvedor.
