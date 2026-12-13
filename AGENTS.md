# AGENTS.md — Epiphyllum Emulator

Este documento é a fonte da verdade para convenções, arquitetura, restrições e o
workflow de execução do projeto. Ele se aplica a todas as alterações realizadas
neste repositório.

## 1. Identidade e compatibilidade

- A apresentação documental do projeto é **Epiphyllum Emulator**.
- A renomeação da documentação está concluída. A renomeação visual completa —
  interface, textos, executáveis, empacotamento e Android — é executada pela
  fase F5 (F5.A0), após conclusão do Beta 1, conforme decisão do desenvolvedor.
- Até a execução da F5.A0, preserve nomes de binários, executáveis, artefatos,
  namespaces, classes, funções, diretórios, alvos CMake, chaves de configuração,
  identificadores de compatibilidade, nomes de pacotes Android e integrações
  externas.
- Na F5.A0, a renomeação cobre a identidade apresentada e os identificadores de
  distribuição (executável, `EMU_DATA_DIR` com migração, `applicationId`
  Android, IDs de pacote Linux/macOS), sempre com migração documentada para os
  dados e instalações existentes.
- Mesmo na F5.A0, preservar: namespaces, classes, funções e diretórios de
  código, alvos CMake, chaves de configuração já persistidas, `EmulatorIDs` e
  demais identificadores de compatibilidade do guest, copyrights históricos,
  atribuições, licenças e integrações externas.
- Preserve a estrutura funcional e a proveniência do código do
  Azahar/Citra. Não faça uma reescrita cosmética de identificadores.
- Não altere copyrights históricos, atribuições de autoria, avisos de
  licença ou textos legais existentes.
- Não altere nomes ou metadados de terceiros sem uma necessidade funcional
  explícita e documentada.
- URLs do upstream permanecem válidas mesmo quando o texto exibido usa a
  identidade Epiphyllum. Não crie URLs que não existam.
- O emulador não deve ser apresentado como afiliado, endossado ou autorizado
  pela Nintendo.

## 2. Hierarquia da governança

A hierarquia de trabalho é **Fases → Ações → Microações**:

1. `AGENTS.md` define as regras permanentes e o workflow obrigatório.
2. `TODO.md` define o roadmap macro em fases e ações.
3. `.local_todo.md` define as microações da única ação em execução.
4. `STATE.md` registra o estado real, as decisões e o ponto exato de parada.

Uma inconsistência entre documentos não autoriza violar `AGENTS.md`.
`STATE.md` não substitui `TODO.md`, e `.local_todo.md` não deve acumular
microações de ações anteriores.

### Regras de escopo

- Apenas uma ação pode estar ativa por vez.
- Durante o fechamento de uma fase, apenas ações essenciais entram: correção,
  documentação, validação, licença/proveniência, identidade de distribuição e
  fechamento. Melhorias estéticas, vitrine, demonstrações e experimentos são
  adiados, salvo decisão explícita do desenvolvedor.
- Toda ação nova deve declarar como ajuda a fechar a fase ativa. Trabalho
  adjacente que não fecha a fase não deve ser iniciado.
- `.local_todo.md` deve ser reescrito do zero ao iniciar outra ação.
- O histórico das microações concluídas permanece no histórico do Git e é
  resumido em `STATE.md`.
- Não implemente uma ação diferente da que está marcada como ativa sem
  decisão explícita do desenvolvedor.
- Avance automaticamente entre as microações da ação ativa. A execução só é
  interrompida ao concluir a ação, salvo bloqueio ou decisão explícita do
  desenvolvedor.

## 3. Workflow obrigatório de execução

### Início de uma ação

1. Confirmar com o desenvolvedor qual ação será executada.
2. Reescrever `.local_todo.md` do zero com as microações atômicas da ação.
3. Registrar em `STATE.md` a ação e a primeira microação.

### Microação

Cada microação deve:

1. Ter um resultado único e verificável.
2. Ser executada integralmente antes de qualquer microação posterior.
3. Ser validada com os testes e verificações relevantes.
4. Ter seu resultado registrado em `STATE.md`.
5. Ser commitada com `STATE.md` no mesmo commit atômico.
6. Prosseguir automaticamente para a próxima microação da ação ativa; se esta
   foi a última, seguir para a conclusão da ação.

A execução só é interrompida ao final de uma ação, ou antes, quando houver
bloqueio, ambiguidade ou uma decisão que exija o desenvolvedor.

Use no commit o formato:

```text
<componente>: <resumo imperativo em inglês>
```

Exemplos:

```text
docs: add Epiphyllum execution governance
video_core: add extensible window adaptation filters
citra_qt: expose window adaptation filter settings
```

Não inclua alterações não relacionadas na mesma microação.

### Conclusão de uma ação

1. Execute a validação completa prevista para a ação.
2. Marque a ação como concluída no `TODO.md`.
3. Atualize `STATE.md` com o resultado e as pendências.
4. Commit e pare para confirmação do desenvolvedor.
5. Após a confirmação, reescreva `.local_todo.md` para a próxima ação.

A parada para confirmação ocorre na conclusão da ação, não ao final de cada
microação.

### Conclusão de uma fase

1. Confirme que todas as ações da fase estão concluídas.
2. Execute as validações de fechamento da fase.
3. Confirme o estado do worktree e o remote/upstream configurado.
4. Faça `push` do branch atual para o upstream configurado, sem `--force`.
5. Registre o resultado do push em `STATE.md`, incluindo a fase concluída.
6. Pare para confirmação antes de iniciar a próxima fase.

Push só é permitido no fechamento de uma fase, salvo instrução explícita do
desenvolvedor.

## 4. Arquitetura do projeto

### Organização principal

| Área | Local | Responsabilidade |
|---|---|---|
| Núcleo | `src/core/` | Emulação, ciclo, serviços e integração com o frontend |
| Comum | `src/common/` | Tipos, logging, filesystem e configurações persistentes |
| Vídeo | `src/video_core/` | Rasterização, surfaces e apresentação |
| OpenGL | `src/video_core/renderer_opengl/` | Backend gráfico OpenGL/GLES |
| Vulkan | `src/video_core/renderer_vulkan/` | Backend gráfico Vulkan |
| Software | `src/video_core/renderer_software/` | Backend de referência em CPU |
| Shaders host | `src/video_core/host_shaders/` | Shaders de apresentação e pós-processamento |
| Frontend desktop | `src/citra_qt/` | Interface Qt e configurações desktop |
| Frontend Android | `src/android/` | Interface Kotlin, JNI e builds Android |
| Libretro | `src/citra_libretro/` | Adaptador do core para libretro |
| Testes | `src/tests/` | Testes unitários Catch2 |
| CI | `.github/workflows/`, `.ci/` | Builds, testes, formatação e empacotamento |

### Pipeline de apresentação

- `VideoCore::RendererBase` define o contrato comum dos renderers.
- OpenGL usa `OGLTextureMailbox` para separar renderização e apresentação.
- Vulkan usa `PresentWindow`, `Scheduler`, fences, semáforos e frames em voo.
- A composição final acontece por tela/olho do 3DS dentro do layout da janela.
- O blit para mailbox/swapchain é transporte final e não deve aplicar uma
  segunda vez o filtro escolhido pelo usuário.

### Filtros

- `TextureFilter` atua sobre texturas do jogo no rasterizador.
- `WindowAdaptationFilter` atua sobre a adaptação das telas do 3DS à janela.
- O pós-processamento configurável em `pp_shader_name` é uma etapa separada.
- Ao introduzir uma nova etapa gráfica, documente a ordem das etapas e
  certifique-se de que os filtros não sejam aplicados duplicadamente.

## 5. Convenções de código

- Use C++20 e o estilo idiomático já presente nos arquivos e classes vizinhos.
- Execute `clang-format` para arquivos C++ e o verificador Kotlin do projeto
  para arquivos Kotlin.
- Preserve include guards, ordem de includes e namespaces dos arquivos vizinhos.
- Prefira propriedade explícita, RAII e recursos não copiáveis quando
  apropriado.
- Não introduza dependências dinâmicas ou bibliotecas grandes sem uma ação
  específica, análise de licença e justificativa de manutenção.
- Evite alocações, compilação de shaders, sincronizações e buscas por string
  no caminho por frame.
- Use nomes descritivos; não use abreviações que ocultem intenção.
- Mantenha asserts e validações úteis para invariantes internas.
- Não amplie refatorações não relacionadas para corrigir ou renomear código
  adjacente.

### Código-fonte e artefatos gerados

- Chaves de configuração compartilhadas devem ser adicionadas em
  `CMakeModules/GenerateSettingKeys.cmake`.
- `src/common/setting_keys.h` e os bindings JNI são gerados; não os edite
  manualmente.
- Novos shaders host devem ser registrados em
  `src/video_core/host_shaders/CMakeLists.txt`.
- Não comite artefatos de build, caches de shader, logs, arquivos temporários
  ou saídas de ferramentas.

## 6. Configurações e compatibilidade

- A fonte runtime da verdade é `Settings::values`.
- Novas opções devem ter default explícito, validação e comportamento
  documentado.
- Configurações por jogo devem respeitar `/use_global` e `/default` do
  frontend Qt.
- Migrações de configuração devem preservar o comportamento anterior quando
  a nova chave ainda não existe.
- Valores ausentes, inválidos ou desconhecidos devem ter fallback seguro e
  determinístico.
- Não reutilize nem altere o significado de uma chave persistente existente.
- Ao remover ou renomear uma opção, implemente primeiro a migração de leitura
  e escrita necessária.
- O frontend Android e o libretro devem ser considerados ao adicionar uma
  opção; não basta alterar apenas o Qt.

## 7. Restrições de performance

- O hot path gráfico não deve alocar memória por frame.
- Recursos GPU devem ser criados e destruídos apenas quando formato,
  dimensões, backend ou configuração que os invalidem mudarem.
- Não usar `glFinish`, `vkQueueWaitIdle`, `device.waitIdle` ou espera
  equivalente no caminho normal de apresentação.
- Preservar o mailbox OpenGL, o `Scheduler` Vulkan e a apresentação assíncrona.
- Em Vulkan, respeitar o tempo de vida dos frames em voo, os layouts de imagem
  e as barreiras de sincronização.
- Evitar feedback loop entre uma imagem sampled e a mesma imagem color
  attachment.
- Filtros e passes intermediários devem ter cache por destino e dimensões,
  evitando realocações em resize alternado entre janelas.
- Mudanças de filtro aplicam-se no limite do frame, nunca no meio de um draw.
- Não troque corretude por economia de memória ou banda sem uma medição.

## 8. Testes e validação

- Toda microação deve executar as validações proporcionais ao seu risco.
- Correções devem incluir teste de regressão quando testável sem GPU.
- Mudanças de apresentação exigem validação visual em layouts relevantes.
- Mudanças Vulkan devem ser verificadas com validation layers quando
  disponíveis.
- Mudanças de shader devem ser compiladas nos paths desktop, GLES e Vulkan
  aplicáveis.
- Quando a CI não puder executar uma validação dependente de GPU, registre a
  limitação e forneça passos reproduzíveis em `STATE.md`.
- Registre em `STATE.md` os comandos executados e o resultado das validações.
- Não declare uma funcionalidade concluída apenas porque compilou.

## 9. Commits, branches e push

- Um commit por microação, contendo apenas arquivos relacionados à microação.
- Faça stage explícito dos caminhos; evite `git add -A` em worktrees com
  alterações alheias.
- Nunca use `git commit --amend`, reescrita de histórico ou force-push sem
  instrução explícita.
- Push somente no fechamento de fase, conforme o workflow.
- Não inclua secrets, credenciais, dumps de memória, saves, ROMs ou dados de
  usuário.
- Preserve a mensagem de commit como registro factual da microação.

## 10. Trabalhos preexistentes do usuário

- Tratar alterações do worktree não produzidas pela microação atual como
  trabalho do usuário.
- Não restaure, descarte, sobrescreva, reformate ou commite alterações
  preexistentes sem autorização explícita.
- Se uma alteração preexistente estiver no mesmo arquivo necessário à
  microação, pare e peça orientação antes de prosseguir.
- No início do projeto, `AI-POLICY.md` estava deletado no worktree. Essa
  exclusão é trabalho preexistente do usuário e não deve ser incluída nos
  commits da implementação sem autorização.

## 11. Renomeação da identidade

- A renomeação documental está concluída e continua valendo: README, guias e
  documentação usam a identidade Epiphyllum.
- A renomeação visual completa é a ação F5.A0, executada somente após a
  confirmação do desenvolvedor, e segue as decisões registradas em `STATE.md`.
- Na F5.A0, renomeie a identidade apresentada ao usuário: textos de interface,
  mensagens, arquivos de empacotamento, ícones, scripts de usuário e tooling.
- Na F5.A0, renomeie também os identificadores de distribuição aprovados:
  executáveis, `EMU_DATA_DIR` (com migração e legado), `applicationId` Android
  e IDs de pacote Linux/macOS.
- Mesmo na F5.A0, não renomeie código interno: namespaces, classes, funções,
  diretórios, alvos CMake, chaves de configuração já persistidas e
  identificadores de compatibilidade do guest.
- Preserve referências ao Citra/Azahar quando forem necessárias para
  atribuição, proveniência, compatibilidade ou rastreabilidade.
- Toda renomeação de identificador de distribuição exige migração documentada
  de dados e instalações existentes.
- A alteração do README e do empacotamento não deve quebrar links para
  recursos, releases, wiki ou compatibilidade existentes.

## 12. Definição de pronto

Uma microação está pronta quando:

1. O resultado solicitado está implementado ou documentado.
2. As validações relevantes foram executadas e registradas.
3. `STATE.md` reflete o estado real e o próximo ponto de parada.
4. O commit contém somente as alterações da microação.
5. A execução prosseguiu para a próxima microação da ação, ou para a
   conclusão da ação quando esta foi a última.

Uma ação está pronta quando todas as suas microações foram concluídas, a
validação da ação passou e o checkbox correspondente foi marcado no
`TODO.md`.

Uma fase está pronta quando todas as ações foram concluídas, as validações de
fechamento passaram, o push foi realizado e `STATE.md` registra o resultado.
