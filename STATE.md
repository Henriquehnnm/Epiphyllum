# STATE.md — Estado atual

Este arquivo registra o estado real do projeto, as decisões tomadas, as
validações executadas e o ponto exato de retomada. Ele não substitui o
roadmap em `TODO.md` nem as regras em `AGENTS.md`.

## Posição atual

- Fase: F0 — Governança, baseline e identidade documental
- Ação: F0.A1 — Inicializar governança
- Microação: F0.A1.M1 — Criar AGENTS.md, STATE.md e .local_todo.md
- Branch: `master`
- Upstream: `origin/master`
- Situação: microação concluída; aguardando confirmação do desenvolvedor

## Progresso

- Última microação concluída: F0.A1.M1
- Última ação concluída: nenhuma
- Última fase concluída e enviada: nenhuma
- Próxima microação planejada: F0.A1.M2 — Criar `TODO.md`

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

- `AGENTS.md`: criado nesta microação.
- `STATE.md`: criado e atualizado nesta microação.
- `.local_todo.md`: criado nesta microação.
- `TODO.md`: ainda será criado na microação F0.A1.M2.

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
  `AI-POLICY.md` antes da criação dos documentos.
- A microação não altera código executável e não exige build ou testes
  automatizados.
- `git diff --check` foi executado sem encontrar erros.
- O commit contém exclusivamente `AGENTS.md`, `STATE.md` e `.local_todo.md`.

## Pendências e riscos

- `TODO.md` ainda não existe e será criado na próxima microação.
- A documentação precisa passar por uma revisão de consistência antes de a
  ação ser encerrada.
- A exclusão preexistente de `AI-POLICY.md` deve continuar isolada dos commits.
- A futura implementação de FSR precisa validar dimensões reais das surfaces
  aceleradas, compatibilidade GLES, barreiras Vulkan e tempo de vida dos
  recursos intermediários.
- Testes visuais e de performance dependem de hardware GPU disponível.

## Ponto exato de parada

A microação F0.A1.M1 foi concluída. O próximo passo autorizado pelo roadmap,
ainda não iniciado, é criar `TODO.md` com o roadmap completo de fases e ações
em F0.A1.M2.

## Próxima microação

**F0.A1.M2 — Criar `TODO.md` com todas as fases e ações aprovadas.**

Ao iniciar essa microação:

1. Reescrever `.local_todo.md` somente se necessário para refletir o estado
   atual.
2. Atualizar este arquivo com a posição da microação.
3. Criar `TODO.md` usando checkboxes `- [ ]` e a hierarquia Fases → Ações.
4. Validar cobertura da feature, ausência de microações no roadmap macro e
   consistência com `AGENTS.md`.
5. Commit e parada para confirmação do desenvolvedor.
