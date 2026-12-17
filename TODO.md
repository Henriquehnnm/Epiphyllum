# TODO.md — Roadmap de implementação

Este arquivo define o roadmap macro do projeto em **Fases → Ações**. As
microações da ação ativa pertencem exclusivamente a `.local_todo.md`.

## Regras do roadmap

- Uma ação só pode ser iniciada depois que a anterior for concluída e
  confirmada pelo desenvolvedor.
- Apenas uma ação fica ativa por vez.
- Cada ação ativa tem suas microações atômicas registradas em
  `.local_todo.md`.
- Uma ação é marcada como concluída somente após sua validação completa.
- O fechamento de uma fase exige push e registro em `STATE.md`, conforme
  `AGENTS.md`.
- Este arquivo não deve conter microações nem listas de execução. Os detalhes
  de execução pertencem a `.local_todo.md`; as decisões, a `STATE.md`.
- Até o Beta 1 fechar, apenas ações essenciais entram, conforme `AGENTS.md`.
  Melhorias estéticas, vitrine, demonstrações e experimentos são adiados.

## Alinhamento macro de Betas

- **Beta 1**: base confiável, identidade, documentação, validação, licença,
  proveniência e fechamento. **Concluído.**
- **Beta 2**: otimizações profundas de desempenho para jogos 3DS pesados, com
  baseline mensurável e metas por plataforma.
- **Beta 3**: qualidade visual avançada (upscaling, filtros e apresentação).
- **Beta 4**: estabilização, debug e endurecimento.
- **RC**: candidato a release, após o Beta 4.
- **Stable**: primeiro lançamento estável, após a RC.
- **Canais de release**: nightly, devel e stable, somente depois do primeiro
  stable.

## F0 — Governança, baseline e identidade documental

**Objetivo:** estabelecer o workflow de execução, registrar o estado inicial,
renomear apenas a documentação para Epiphyllum Emulator e documentar a
arquitetura gráfica antes de alterar código funcional.

**Estado da fase:** concluída e enviada em 2026-12-09
(`56bf53da3..58eb8023e`).

- [x] **F0.A1 — Inicializar governança do projeto**
  - Criar `AGENTS.md`, `TODO.md`, `.local_todo.md` e `STATE.md`.
  - Definir hierarquia Fases → Ações → Microações, regras de commit e push.
  - Validar consistência dos documentos e isolar alterações preexistentes.

- [x] **F0.A2 — Renomear a identidade documental para Epiphyllum Emulator**
  - Atualizar README e documentação de usuário/desenvolvedor.
  - Preservar copyrights, atribuições, URLs, namespaces e identificadores.
  - Não alterar binários, pacotes, alvos de build ou chaves de configuração.

- [x] **F0.A3 — Documentar o pipeline de apresentação e filtros**
  - Registrar a ordem: surface → filtro → composição → pós-processamento →
    mailbox/swapchain.
  - Documentar `TextureFilter`, `WindowAdaptationFilter` e pós-processamento.
  - Identificar os pontos de integração OpenGL, Vulkan e software.

- [x] **F0.A4 — Registrar o baseline de build e testes**
  - Confirmar o build desktop disponível no ambiente.
  - Executar a suíte de testes existente e registrar o resultado.
  - Documentar limitações de GPU/CI e comandos reproduzíveis em `STATE.md`.

## F1 — Modelo de configuração e opções de filtro

**Objetivo:** introduzir o modelo persistente de seleção do filtro de adaptação
de janela, com migração segura e exposição nos frontends, sem alterar ainda o
pipeline gráfico.

- [x] **F1.A1 — Adicionar enum e settings do filtro de adaptação**
  - Introduzir `WindowAdaptationFilter` com Nearest, Bilinear, Bicubic,
    Lanczos e Fsr1.
  - Adicionar `window_adaptation_filter` e `fsr_sharpness` em
    `CMakeModules/GenerateSettingKeys.cmake` e em `Settings::values`.
  - Definir Bilinear como default e validação determinística de valores.

- [x] **F1.A2 — Implementar migração e compatibilidade de configuração**
  - Mapear `filter_mode=false` para Nearest e `filter_mode=true` para Bilinear.
  - Preservar o comportamento anterior na ausência ou invalidez da nova chave.
  - Manter `/use_global` e `/default` no frontend Qt.

- [x] **F1.A3 — Expor as opções no frontend Qt**
  - Adicionar controles de filtro e nitidez FSR na configuração de melhorias.
  - Aplicar mudanças no limite do frame, sem reiniciar a emulação.
  - Garantir que a UI reflita os valores persistidos e os defaults.

- [x] **F1.A4 — Integrar defaults e compatibilidade Android/libretro**
  - Garantir que Android e JNI leiam a nova configuração sem regressão.
  - Manter o libretro em Nearest ou no comportamento anterior documentado.
  - Validar que nenhuma chave persistente existente foi ressignificada.

- [x] **F1.R — Corrigir validação, migração e integração per-game**
  - Recuperar o helper de migração e os testes fora do histórico.
  - Corrigir a migração Qt por presença, validade e escopo, sem escrever no
    slot global ao ler configuração por jogo.
  - Corrigir a UI per-game da nitidez FSR e restaurar o controle legado até a
    F2.
  - Completar a migração Android/JNI e as chaves Kotlin.
  - Validar build, testes e documentação; push permanece para o fechamento da
    fase.

- [x] **F1.R2 — Fechar as ressalvas da correção F1**
  - Proteger a escrita global da nitidez FSR com `UsingGlobal()`.
  - Alinhar a documentação com a vigência de `filter_mode` até a F2.

## F2 — Abstração de filtros e pipeline de composição

**Objetivo:** implementar a arquitetura extensível de filtros de adaptação de
janela e integrar os filtros convencionais na composição por tela/olho do 3DS,
sem dupla aplicação no transporte final.

- [x] **F2.A1 — Criar a abstração comum de filtros de adaptação**
  - Definir contrato/registro de filtros no `video_core`.
  - Separar claramente `TextureFilter`, `WindowAdaptationFilter` e
    pós-processamento.
  - Definir fallback seguro para filtros indisponíveis.

- [x] **F2.A2 — Ativar Nearest/Bilinear e retirar o controle legado**
  - Selecionar samplers pela nova configuração em OpenGL e Vulkan.
  - Resolver Bicubic, Lanczos e Fsr1 temporariamente para Bilinear.
  - Retirar o blit de transporte da consulta a `filter_mode`.
  - Remover o checkbox legado sem remover a migração da chave.

- [x] **F2.A3 — Implementar shaders Bicubic e Lanczos**
  - Adicionar shaders de adaptação para OpenGL/GLES e Vulkan.
  - Registrar os shaders em `host_shaders/CMakeLists.txt`.
  - Definir coordenadas, bordas e normalização dos pesos.
  - Adicionar testes CPU de pesos e bordas.

- [x] **F2.A4 — Integrar filtros convencionais na composição OpenGL**
  - Aplicar o filtro por tela/olho antes da composição final.
  - Usar mailbox e `OpenGLState` sem sincronizações adicionais.
  - Reutilizar recursos GPU por formato e dimensões.

- [x] **F2.A5 — Integrar filtros convencionais na composição Vulkan**
  - Aplicar o filtro por tela/olho antes da composição final.
  - Respeitar `Scheduler`, frames em voo, layouts e barreiras.
  - Evitar feedback loop entre imagem sampled e color attachment.

- [x] **F2.A6 — Validar filtros convencionais**
  - Adicionar testes de regressão independentes de GPU quando possível.
  - Executar validação visual nos layouts relevantes.
  - Registrar comandos, limitações e resultados em `STATE.md`.

- [x] **F2.R — Corrigir as invariantes do pré-passe de adaptação**
  - Não gravar blend constants fora do render pass no pré-passe Vulkan.
  - Não reaplicar o flip no intermediário OpenGL; flip apenas na composição.
  - Desabilitar blending durante o passe intermediário OpenGL.
  - Revalidar builds, testes, shaders e documentar as limitações de GPU.

## F3 — Integração AMD FSR 1

**Objetivo:** adicionar AMD FidelityFX Super Resolution 1 (EASU + RCAS) como
filtro de adaptação de janela, com fallback seguro e suporte aos backends
aplicáveis.

- [x] **F3.A1 — Vendorizar o FidelityFX FSR 1**
  - Fixar a fonte oficial em `externals/fidelityfx-fsr1/`.
  - Incluir licença, proveniência e versão de referência.
  - Registrar a integração de build sem dependência dinâmica.

- [x] **F3.A2 — Implementar EASU e RCAS no backend OpenGL**
  - Compilar os passes uma única vez por configuração.
  - Tratar upscale, escala 1:1 e entradas inválidas com fallback Bilinear.
  - Reutilizar destinos intermediários por dimensões.

- [x] **F3.A3 — Implementar EASU e RCAS no backend Vulkan**
  - Integrar os passes ao `Scheduler` e aos frames em voo.
  - Aplicar barreiras, layouts e lifetime corretos aos recursos.
  - Reutilizar destinos intermediários sem alocação por frame.

- [x] **F3.A4 — Garantir fallback e compatibilidade GLES**
  - Definir o caminho FP32/GLES suportado e as condições de fallback.
  - Evitar falha de shader ou formato em dispositivos incompatíveis.
  - Manter Bilinear quando FSR não puder ser aplicado.

- [x] **F3.A5 — Expor nitidez FSR e integrar à configuração**
  - Aplicar `fsr_sharpness` no passe RCAS.
  - Validar limites, default e persistência da nitidez.
  - Atualizar a UI Qt e os defaults de Android/libretro quando aplicável.

- [x] **F3.A6 — Validar qualidade e performance do FSR**
  - Validar visualmente em layouts de tela única, dupla e estereoscópica.
  - Verificar ausência de stalls, alocações por frame e dupla aplicação.
  - Executar validation layers Vulkan quando disponíveis.

- [x] **F3.R — Corrigir a orientação dos passes de adaptação**
  - Corrigir a inversão vertical da composição OpenGL dos intermediários.
  - Aplicar rotação e subretângulo da origem no EASU dos dois backends.
  - Usar dimensões lógicas da origem na aplicabilidade do FSR.

## F4 — Apresentação, captura e dumping

**Objetivo:** introduzir o ambient blur das áreas vazias e garantir que
screenshots e video dumping usem exatamente a composição filtrada exibida,
sem reaplicar o filtro no transporte final.

- [x] **F4.A0 — Adicionar ambient blur nas áreas vazias**
  - Usar somente a tela superior como fonte, sem contribuição da tela
    inferior, preservando o comportamento atual quando desativado.
  - Aplicar crop em modo Cover com pequeno overscan, mapeando corretamente
    a textura rotacionada do 3DS por orientação e `display_texcoords`.
  - Aplicar blur leve, dessaturação, escurecimento configurável e suavização
    temporal para evitar flashes em transições de cena.
  - Integrar o ambiente à composição antes das telas para que screenshots e
    video dumping capturem o mesmo resultado exibido.
  - Implementar OpenGL como prioridade e Vulkan com barreiras, layouts e
    caches sem alocação por frame.

- [x] **F4.A1 — Garantir a persistência das novas configurações**
  - Registrar em `QtConfig` leitura e escrita de toda chave introduzida pelo
    fork, evitando perda de valor ao fechar e reabrir o emulador.
  - Cobrir o escopo global e o comportamento por jogo.
  - Adicionar guarda automatizada para novas chaves e validar ponta a ponta.

- [x] **F4.A2 — Garantir composição filtrada em screenshots**
  - Capturar a mesma composição apresentada ao usuário.
  - Cobrir todos os filtros e layouts suportados.
  - Adicionar teste de regressão quando testável sem GPU.

- [x] **F4.A3 — Garantir composição filtrada em video dumping**
  - Usar o mesmo caminho de composição da apresentação.
  - Evitar segunda filtragem ou divergência de dimensões.
  - Validar quadros e formato de saída.

- [x] **F4.A4 — Validar o transporte final sem filtragem adicional**
  - Auditar mailbox OpenGL e swapchain Vulkan.
  - Confirmar que apenas a composição final é transportada.
  - Registrar evidências em `STATE.md`.

- [x] **F4.A5 — Executar testes de regressão e performance**
  - Medir custo dos filtros e do FSR nos backends disponíveis.
  - Verificar resize alternado sem realocações excessivas.
  - Registrar limitações de hardware e passos reproduzíveis.

## F5 — Documentação, estabilização e fechamento do Beta 1

**Objetivo:** consolidar a documentação do Beta 1, revisar licenças e
proveniência, executar a validação final e preparar o fechamento da fase.

- [x] **F5.A0 — Renomeação completa da identidade para Epiphyllum**
  - Renomear a identidade apresentada ao usuário: textos da interface, About,
    mensagens de log visíveis, empacotamento e ícones em `dist/`, scripts de
    usuário e tooling do projeto.
  - Renomear os identificadores de distribuição aprovados: executáveis,
    `EMU_DATA_DIR` com migração e legado, IDs de pacote Linux. O
    `applicationId` Android e o identificador de bundle macOS foram adiados
    por decisão do desenvolvedor e estão em F5.A7.
  - Preservar atribuições, avisos de copyright, licenças e proveniência
    Citra/Azahar, além de URLs upstream válidas.
  - Preservar código interno: namespaces, classes, funções, diretórios, alvos
    CMake, chaves de configuração já persistidas, `EmulatorIDs` e diretórios
    `LEGACY_*_DATA_DIR`.
  - Desativar o `update_checker` até a publicação do primeiro release.
  - Implementar migração de dados do usuário (`azahar-emu` → `epiphyllum-emu`)
    com fallback determinístico para o caminho legado.
  - Registrar em `STATE.md` o que foi renomeado, o que permaneceu e o motivo.

- [x] **F5.A1 — Atualizar a documentação de usuário**
  - Documentar filtros, FSR, nitidez, defaults e fallbacks.
  - Explicar a diferença entre filtro de textura, adaptação de janela e
    pós-processamento.
  - Preservar links, atribuições e identidade Epiphyllum.

- [x] **F5.A2 — Atualizar a documentação de desenvolvimento**
  - Registrar arquitetura, ordem das etapas e pontos de extensão.
  - Documentar contratos dos backends e critérios de fallback.
  - Atualizar `STATE.md` com decisões e dívidas remanescentes.

- [x] **F5.A3 — Revisar licenças e proveniência**
  - Conferir licença do FidelityFX FSR 1 e dos shaders derivados.
  - Confirmar atribuições e avisos legais preservados.
  - Registrar a revisão em `STATE.md`.

- [x] **F5.A4 — Executar a validação final multiplataforma**
  - Compilar os alvos aplicáveis e executar a suíte de testes.
  - Validar OpenGL, Vulkan, GLES e caminhos de fallback disponíveis.
  - Registrar resultados e limitações em `STATE.md`.

- [x] **F5.A5 — Encerrar o Beta 1 e preparar o push**
  - Confirmar que todas as ações anteriores estão concluídas.
  - Conferir o worktree e o upstream configurado.
  - Fazer push do branch atual sem `--force` e registrar em `STATE.md`.

- [x] **F5.A6 — Documentar a sincronização com o upstream Azahar**
  - Definir modelo de branches, remotes, cadência e procedimento de merge.
  - Registrar o ledger de divergências e a política de conflitos.
  - Definir versionamento `epi-vX.Y.Z`, mapeamento de base e rollback.
  - Documento: `docs/azahar_sync.md`.
  - Executada antecipadamente por decisão do desenvolvedor durante a F4.

- [x] **F5.A8 — Corrigir a interposição do LibreSSL no seletor de arquivos**
  - Ocultar os símbolos do LibreSSL estático exportados pelos executáveis
    Linux e pelo core libretro, que interpõem a OpenSSL dinâmica do Qt/KIO.
  - Aplicar `--exclude-libs,libcrypto.a:libssl.a` em `citra_meta`,
    `citra_room_standalone` e `citra_libretro`.
  - Revalidar o file picker e a suíte de testes; registrar em `STATE.md`.

- [x] **F5.A9 — Corrigir o tema de ícones da interface**
  - Fazer os ícones padrão do Qt (botões, menus e diálogos) seguirem o tema
    de ícones do sistema, como o seletor de arquivos nativo.
  - Evitar que `/usr/share/icons/default` (Fedora) sombreie o tema `default`
    empacotado no recurso `:/icons`.
  - Validar claro/escuro e registrar em `STATE.md`.

- [x] **F5.A10 — Substituir os logos do projeto pela arte definitiva**
  - Substituir a arte provisória e os vetores remanescentes do Azahar pelos
    logos Epiphyllum colorido e simbólico fornecidos pelo desenvolvedor.
  - Gerar PNGs, SVG, ICO, ICNS, ícones do tema Qt e recursos do Android a
    partir das duas fontes, preservando nomes internos e caminhos existentes.
  - Validar o build, a janela Sobre e a suíte; registrar em `STATE.md`.

- [x] **F5.A11 — Reescrever o README com as informações reais do projeto**
  - Reescrever o `README.md` do zero, sem badges, links ou identidade do
    Azahar, e sem afirmar que segue o legado do Azahar.
  - Documentar o que o projeto é, os recursos realmente implementados, as
    plataformas, os requisitos, o build, a documentação, a estrutura do
    repositório, a contribuição, a licença e a isenção.
  - Validar links relativos e conferir os fatos contra o código antes de
    encerrar; registrar em `STATE.md`.

- [x] **F5.A13 — Publicar capturas de demonstração no README**
  - Adicionar capturas reais do emulador ao `README.md`, com nota explícita de
    que o material é apenas de demonstração e não incentiva pirataria.
  - Declarar que o emulador deve ser usado apenas com jogos obtidos
    legalmente e backups criados pelo próprio usuário.
  - Validar os links dos assets e registrar o resultado em `STATE.md`.

- [x] **F5.A14 — Criar a landing page do projeto com Astro e Tailwind**
  - Estruturar `site/` como projeto Astro + Tailwind CSS, preservando o design
    escuro em frama recebido do desenvolvedor.
  - Adaptar o conteúdo ao escopo real do projeto: qualidade visual, filtros,
    desempenho, captura, plataformas, status, comunidade e legalidade.
  - Usar apenas assets do próprio projeto e material de demonstração com nota
    de direito autoral clara.
  - Validar build estático e links do site; registrar em `STATE.md`.

- [x] **F5.A15 — Corrigir links externos hardcoded em produto e recursos**
  - Substituir links herdados do Azahar, Citra ou Lime3DS em interfaces e
    recursos do produto, como os links de *Website*, *Source Code*,
    *Contributors* e *License* da janela Sobre.
  - Auditar também Android, Qt, empacotamento, documentação e demais arquivos
    de recurso antes de encerrar.
  - Preservar apenas URLs exigidas por licença, atribuição ou proveniência.
  - Validar build, janela Sobre e suíte; registrar em `STATE.md`.

- [x] **F5.A16 — Realinhar governança ao escopo atual**
  - Registrar o modelo macro de Betas 1 a 4, RC, stable e canais.
  - Adicionar a regra de escopo essencial durante o fechamento do Beta 1.
  - Confirmar que as pendências da F5 seguem sendo o foco do projeto.
  - Validar consistência entre `AGENTS.md`, `TODO.md` e `STATE.md`.

- [x] **F5.A17 — Publicar a release Beta 1 no GitHub**
  - Criar a pré-release `epi-v0.1.0-beta.1` no `origin`, sem binários.
  - Versionar as notas em `docs/release-notes/beta-1.md`.
  - Registrar base upstream Azahar `2127.0.1`, divergências e limitações.
  - Atualizar `README.md`, `TODO.md` e `STATE.md`; publicar e registrar a URL.

## F5.P1 — Distribuição pós-Beta 1

**Objetivo:** concluir a renomeação de distribuição do Android e do macOS,
movida para fora do fechamento do Beta 1 por decisão explícita do
desenvolvedor.

**Status:** concluída em 2026-12-16; push do `master` registrado em `STATE.md`.

- [x] **F5.A7 — Concluir a renomeação de distribuição no Android e macOS**
  - Retirada da fase F5 em 2026-12-13 para permitir o fechamento do Beta 1.
  - Android: `applicationId` vanilla `org.epiphyllum.emu`; flavor `googlePlay`
    mantém `io.github.lime3ds.android` até a fase RC.
  - Android: `app_name`, recursos de marca e `LOG_FILE`
    (`azahar_log.txt` → `epiphyllum_log.txt`) com leitura compatível dos nomes
    antigos.
  - macOS: `MACOSX_BUNDLE_GUI_IDENTIFIER` `org.epiphyllum.emu`,
    `Azahar.app`/`azahar.icns` e scripts `.ci/macos*.sh`.
  - Validação macOS pelo job `macos` do GitHub Actions; celular do
    desenvolvedor para o smoke test Android.
  - Preservar código interno, `EmulatorIDs`, `LEGACY_*_DATA_DIR`, copyrights,
    licenças e URLs upstream válidas.

## F6 — Desempenho profundo — início do Beta 2

**Objetivo:** elevar o desempenho de jogos 3DS pesados no desktop e no Android,
com foco em Xenoblade Chronicles 3D e Sonic & All-Stars Racing Transformed,
partindo de um baseline reproduzível, sem sacrificar corretude, licença ou
proveniência.

- [ ] **F6.A1 — Criar baseline reproduzível e instrumentação**
  - Medir frame time, FPS médio, 1% low, uso de CPU por thread e GPU em
    cenários fixos: Xenoblade e Sonic, desktop OpenGL/Vulkan e Android Vulkan.
  - Cobrir a matriz 1x/2x/4x, filtros desligados/xBRZ, ambient blur
    desligado/ligado, vsync desligado e frame limit 100/turbo.
  - Documentar comandos, versões e limitações; usar `perf`/`intel-gpu-tools`
    quando disponíveis e tracing interno quando não.
  - Registrar o baseline em `STATE.md` e em um relatório versionado em
    `docs/`.
  - Corrigir a dessincronia do movie TAS: o stream gravado entrelaça estados de
    dispositivos com cadência de polling do guest, e o playback precisa manter o
    stream por frame alinhado (bloqueador da captura determinística).

- [ ] **F6.A2 — Sincronizar as otimizações de performance do upstream**
  - Integrar o `upstream/master` (Azahar) por merge, com prioridade para
    half-precision de fragment shaders, áudio DSP, save states e hacks de
    renderização recentes.
  - Resolver conflitos preservando a identidade Epiphyllum, os filtros e as
    configurações persistidas.
  - Medir o delta no baseline e registrar o resultado.

- [ ] **F6.A3 — Otimizar o caminho de CPU**
  - Profile dos hot paths de kernel/HLE, PICA, shader JIT e áudio com `perf`.
  - Reduzir locks, alocações e despachos desnecessários no caminho por frame.
  - Metas: melhorar FPS médio e 1% low sem regressão nos testes.

- [ ] **F6.A4 — Otimizar os backends gráficos**
  - OpenGL: reduzir binds/estado redundante, uploads e passes; preservar o
    mailbox e evitar `glFinish`.
  - Vulkan: pipeline cache, descriptors, render passes e sincronização;
    corrigir gargalos de apresentação e frames em voo.
  - Medir cada mudança no harness do F6.A1.

- [ ] **F6.A5 — Criar perfis de desempenho e defaults seguros**
  - Definir perfis (Qualidade/Equilibrado/Desempenho) ou defaults por
    plataforma, com foco em jogos pesados e GPUs móveis.
  - Garantir migração de configuração, `/use_global` e paridade Qt/Android.
  - Documentar os perfis e validar os fallbacks.

- [ ] **F6.A6 — Validar os jogos-alvo e travar metas mensuráveis**
  - Medir Xenoblade Chronicles 3D e Sonic & All-Stars Racing Transformed no
    desktop e no Android contra o baseline.
  - Travar metas finais de FPS médio e 1% low por cenário, após o baseline.
  - Conferir ausência de regressão visual nos filtros e de filtragem duplicada.

## F7 — Fechamento do Beta 2

**Objetivo:** consolidar as métricas de desempenho, revisar licenças e
proveniência, atualizar a documentação e encerrar o Beta 2 com push.

- [ ] **F7.A1 — Documentar as otimizações e os perfis do Beta 2**
  - Documentar hot paths otimizados, perfis, defaults e limitações por
    plataforma.
  - Atualizar `docs/development.md`, `docs/user_guide.md` e as notas de
    release.

- [ ] **F7.A2 — Revisar licenças e proveniência do Beta 2**
  - Conferir licenças de código e shaders integrados do upstream.
  - Confirmar atribuições e avisos legais; registrar em `STATE.md`.

- [ ] **F7.A3 — Consolidar métricas e limitações do Beta 2**
  - Reunir FPS médio, 1% low, frame time, CPU/GPU e limitações de hardware.
  - Confirmar o roteiro reproduzível e a ausência de regressões visuais.

- [ ] **F7.A4 — Encerrar o Beta 2 e preparar o push**
  - Confirmar que todas as ações anteriores estão concluídas.
  - Conferir o worktree e o upstream configurado.
  - Fazer push do branch atual sem `--force` e registrar em `STATE.md`.

## F8 — Qualidade visual avançada — início do Beta 3

**Objetivo:** elevar a qualidade visual de assets estáticos no backend
prioritário OpenGL, preservando compatibilidade com o Vulkan experimental,
sem introduzir APIs proprietárias, dependências dinâmicas ou vetores de
movimento.

- [ ] **F8.A1 — Instrumentar upscaling e criar baseline de qualidade**
  - Adicionar métricas assíncronas de GPU, fila, stales, VRAM e uploads.
  - Cachear temporários existentes por dimensões antes de ampliar o sistema.
  - Criar um corpus de referência com fontes, UI, texturas realistas, ETC1,
    alpha, normals maps e gradientes.

- [ ] **F8.A2 — Adicionar fila assíncrona e versionamento no Texture Cache**
  - Versionar surfaces por geração e coalescer uploads sujos.
  - Preservar a surface nativa para compatibilidade e usar a surface
    ampliada somente para amostragem.
  - Publicar resultados completos com fallback imediato enquanto o job
    não estiver pronto, sem `glFinish` no caminho por frame.

- [ ] **F8.A3 — Implementar o primeiro upscaler avançado**
  - Priorizar RAVU e ArtCNN para UI/line art; avaliar FSRCNNX para conteúdo
    realista sem usar variantes LineArt de forma geral.
  - Implementar passes em GLSL/OpenGL, com shared memory e fallback FP32.
  - Tratar fixed 2x, resampling até `res_scale`, alpha, mipmaps e wrap sem
    distorcer ou esticar.

- [ ] **F8.A4 — Adicionar classificação, perfis e custom textures**
  - Excluir depth, normal maps, shadow maps, render targets e texturas de
    dados do upscaling neural sem evidência explícita.
  - Criar roteamento conservador por jogo, hash e geração, sem classificação
    automática irreversível.
  - Permitir overrides por textura e prioridade para custom texture packs.

- [ ] **F8.A5 — Refinar amostragem e apresentação**
  - Adicionar anisotropic filtering por capacidade, com clamps e limites.
  - Avaliar negative LOD bias apenas por perfil, sem ajuste global agressivo.
  - Adicionar anti-ringing, deband conservador e SMAA opcional por perfil.
  - Evitar sharpen duplo: RCAS deve ser o último sharpening e ser reduzido
    quando outro upscaler estiver ativo.

- [ ] **F8.A6 — Otimizar tempo real e evitar micro-stuttering**
  - Implementar time-slicing e orçamento por frame antes de múltiplos
    contextos OpenGL.
  - Avaliar worker com shared context apenas se os timers justificarem.
  - Garantir fences, rebind, lifetime, feedback loops e paridade Vulkan sem
    esperas ociosas.

- [ ] **F8.A7 — Avaliar libplacebo de forma condicionada**
  - Restringir o experimento ao estágio de apresentação OpenGL, sem dupla
    escala e sem substituir a pipeline atual automaticamente.
  - Medir ganho de EWA Lanczos, deband e shaders `.hook` sobre a pipeline
    nativa antes de decidir pela dependência.
  - Registrar licença, manutenção, estado OpenGL e riscos antes de qualquer
    integração.

- [ ] **F8.A8 — Validar qualidade e performance do Beta 3**
  - Executar validações visuais em layouts simples, duplos, estéreo,
    rotacionados e com resize alternado.
  - Confirmar ausência de alocações por frame, stalls e dupla filtragem.
  - Registrar custos, limitações de hardware e roteiro reproduzível em
    `STATE.md`.

## F9 — Fechamento do Beta 3

**Objetivo:** consolidar a documentação e as métricas do Beta 3, revisar
proveniência, executar a validação final e encerrar a fase com push.

- [ ] **F9.A1 — Atualizar a documentação do Beta 3**
  - Documentar upscaling avançado, classificação de texturas, perfis e
    fallbacks.
  - Explicar a política de filtros para UI/fontes e conteúdo realista.
  - Preservar links, atribuições e identidade Epiphyllum.

- [ ] **F9.A2 — Revisar licenças e proveniência do Beta 3**
  - Conferir licenças dos algoritmos e shaders derivados introduzidos.
  - Confirmar atribuições e avisos legais preservados.
  - Registrar a revisão em `STATE.md`.

- [ ] **F9.A3 — Consolidar métricas e limitações do Beta 3**
  - Reunir medições de GPU, frame time, stuttering, VRAM e uploads.
  - Registrar limitações de hardware e roteiro reproduzível.
  - Confirmar ausência de stalls e de filtragem duplicada.

- [ ] **F9.A4 — Encerrar o Beta 3 e preparar o push**
  - Confirmar que todas as ações anteriores estão concluídas.
  - Conferir o worktree e o upstream configurado.
  - Fazer push do branch atual sem `--force` e registrar em `STATE.md`.

## Histórico de conclusão

| Item | Estado | Commit/observação |
|---|---|---|
| F0.A1 | Concluída | Governança inicial validada; histórico em STATE.md |
| F0.A2 | Concluída | Identidade documental renomeada; histórico em STATE.md |
| F0.A3 | Concluída | Pipeline de apresentação documentado; histórico em STATE.md |
| F0.A4 | Concluída | Baseline de build e testes registrado; histórico em STATE.md |
| F0 (fase) | Concluída e enviada | Push `56bf53da3..58eb8023e`; detalhes em STATE.md |
| F1.A1–F1.A4 | Concluídas | Commits `12ef219ef..d555b90c7`; detalhes em STATE.md |
| F1.R/F1.R2 | Concluídas e enviadas | Commits `fc667896e`; detalhes em STATE.md |
| F2.A1–F2.A6 | Concluídas e enviadas | Push `21b59c564..d5f0e9547`; detalhes em STATE.md |
| F2 (fase) | Concluída e enviada | Push `21b59c564..d5f0e9547`; detalhes em STATE.md |
| F4.A0 | Concluída | Revisão de identidade documental; detalhes em STATE.md |
| F5 (fase) | Concluída e enviada | Push `15ece98a6..6fce3b218`; F5.A7 movida para F5.P1; detalhes em STATE.md |
| F5.A17 | Concluída | Pré-release `epi-v0.1.0-beta.1` publicada em 2026-12-14; somente código-fonte |
| F5.P1 | Concluída e enviada | Push `a1f736164..b653b7448`; distribuição Android/macOS validada em 2026-12-16 |
| F6–F9 | Pendentes | Beta 2 = desempenho profundo (F6/F7); Beta 3 = qualidade visual avançada (F8/F9) |
