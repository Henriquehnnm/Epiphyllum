# Pipeline de apresentação e filtros

Este documento descreve a ordem real das etapas que transformam o framebuffer
produzido pela emulação do PICA na imagem apresentada na janela do
Epiphyllum Emulator. Ele também separa as etapas de filtragem que não devem
ser confundidas.

A base de código herdada do Azahar/Citra preserva nomes de classes, funções,
configurações e shaders. Este documento usa esses nomes como referência
factual; ele não propõe renomeações.

## 1. Terminologia

- **Framebuffer guest**: imagem de uma tela ou olho produzida pela emulação
  do PICA e armazenada na memória emulada.
- **Surface de tela**: representação acelerada do framebuffer guest usada
  pelo renderer. Pode ser uma textura, um renderbuffer ou uma imagem Vulkan.
- **Layout de framebuffer**: estrutura `Layout::FramebufferLayout` que define
  dimensões, posição das telas, modo estéreo, opacidades e tela adicional.
- **Adaptação de janela**: escolha de como a surface de cada tela ou olho é
  amostrada e posicionada dentro do layout da janela.
- **Composição**: desenho das telas no destino de apresentação, incluindo
  layout, opacidades, cursor quando aplicável e shaders de apresentação.
- **Captura**: renderização adicional para screenshot ou video dumping.
- **Transporte final**: cópia ou blit da composição para o mailbox OpenGL ou
  para a swapchain Vulkan.
- **Filtro de textura**: filtro aplicado às texturas do jogo antes que elas
  sejam amostradas pelas draws do PICA.
- **Filtro de adaptação de janela**: filtro aplicado ao amostrar a surface de
  cada tela ou olho durante a composição.
- **Pós-processamento**: efeito aplicado sobre a imagem composta, depois da
  adaptação de janela e antes da apresentação.

## 2. Ordem canônica das etapas

1. **Renderização guest**: o PICA produz os framebuffers das telas e dos
   olhos na memória emulada.
2. **Aquisição da surface**: o renderer obtém ou atualiza uma surface de tela
   a partir do framebuffer guest.
3. **Adaptação de janela por tela/olho**: cada surface é amostrada com o
   filtro de adaptação e desenhada na posição correspondente do layout.
4. **Composição**: as telas são combinadas no destino de apresentação, com
   opacidades, tela adicional, cursor quando aplicável e shaders de
   apresentação.
5. **Captura**: quando solicitado, screenshot ou video dumping renderiza a
   mesma composição filtrada em um destino separado.
6. **Transporte final**: a composição é copiada ou blitada para o mailbox ou
   para a swapchain, sem aplicar novamente o filtro de adaptação.

```text
framebuffer guest
    -> surface de tela
    -> adaptação por tela/olho (filtro de adaptação de janela)
    -> composição no layout
    -> captura/dumping (quando solicitado)
    -> transporte final (mailbox OpenGL ou swapchain Vulkan)
```

A captura não substitui a apresentação normal: ela é uma renderização
adicional da mesma composição. O transporte final não é uma etapa de
filtragem; ele apenas entrega a imagem já composta ao frontend.

## 3. Etapas de filtragem

### 3.1 Filtro de textura (`TextureFilter`)

`Settings::values.texture_filter` usa o enum `Settings::TextureFilter` e atua
nas texturas do jogo. Os valores atuais são `NoFilter`, `Anime4K`, `Bicubic`,
`ScaleForce`, `xBRZ` e `MMPX`.

Essa etapa pertence ao rasterizer cache e aos blit helpers de textura. Ela
pode aumentar a resolução das surfaces de textura e aplicar shaders de
upscaling registrados em `src/video_core/host_shaders/texture_filtering/`.
Não é um filtro da imagem final da janela.

### 3.2 Filtro de adaptação de janela

Hoje a seleção é feita por `Settings::values.filter_mode`, um booleano com
default `true`:

- `true`: amostragem linear (bilinear).
- `false`: amostragem nearest.

O filtro é aplicado durante o desenho de cada tela ou olho no layout. Ele é o
ponto que será generalizado para `WindowAdaptationFilter`, com as opções
Nearest, Bilinear, Bicubic, Lanczos e Fsr1.

A implementação futura deve aplicar essa etapa uma única vez por tela/olho,
antes da composição final. O transporte para mailbox ou swapchain não deve
reaplicar a escolha do usuário.

### 3.3 Pós-processamento

`Settings::values.pp_shader_name` seleciona um shader de pós-processamento, e
`Settings::values.anaglyph_shader_name` seleciona o shader do modo anáglifo.
No código atual, os dois são consumidos apenas pelo backend OpenGL, onde o
shader é integrado ao fragment shader de apresentação.

Pós-processamento é uma etapa separada da adaptação de janela. Ele atua sobre
a imagem já composta e não deve ser confundido com `TextureFilter` nem com o
futuro `WindowAdaptationFilter`.

### 3.4 Amostragem de textura (`TextureSampling`)

`Settings::values.texture_sampling` usa o enum `Settings::TextureSampling`
com os valores `GameControlled`, `NearestNeighbor` e `Linear`. Ele substitui
a filtragem definida pelo próprio jogo ao criar samplers de textura no
rasterizer cache.

Essa configuração controla a amostragem das texturas guest. Ela não altera a
adaptação da imagem final e não substitui `TextureFilter`.

## 4. Configurações relevantes

| Configuração | Tipo atual | Default | Etapa | Observações |
|---|---|---|---|---|
| `texture_filter` | `Settings::TextureFilter` | `NoFilter` | Textura do jogo | Upscaling de texturas guest no rasterizer cache |
| `texture_sampling` | `Settings::TextureSampling` | `GameControlled` | Amostragem de textura | Substitui a filtragem definida pelo jogo |
| `filter_mode` | `bool` | `true` | Adaptação de janela | `true` = linear, `false` = nearest; será migrado |
| `pp_shader_name` | `std::string` | `None (builtin)` | Pós-processamento | Consumido apenas pelo OpenGL atualmente |
| `anaglyph_shader_name` | `std::string` | `Dubois (builtin)` | Pós-processamento anáglifo | Consumido apenas pelo OpenGL atualmente |
| `window_adaptation_filter` | planejado: enum | planejado: Bilinear | Adaptação de janela | Nearest=0, Bilinear=1, Bicubic=2, Lanczos=3, Fsr1=4 |
| `fsr_sharpness` | planejado: float | definido em F1 | RCAS do FSR 1 | Faixa e validação serão definidas na implementação |

`filter_mode` é uma `SwitchableSetting`, portanto respeita o escopo global e
as configurações por jogo do frontend. A migração para
`window_adaptation_filter` deve preservar esse comportamento e aplicar a
seguinte equivalência:

- `filter_mode=false` → `Nearest`.
- `filter_mode=true` → `Bilinear`.
- Chave ausente ou inválida → `Bilinear`.

## 5. Critérios de separação

- `TextureFilter` atua antes do sampling das texturas do jogo; não atua sobre
  o layout da janela.
- O filtro de adaptação de janela atua uma vez por tela/olho durante a
  composição; não atua sobre texturas guest.
- Pós-processamento atua sobre a imagem composta; não deve ser aplicado no
  rasterizer cache nem no transporte final.
- O transporte final entrega a composição já filtrada; não é uma etapa de
  filtragem independente.
- Screenshots e video dumping devem usar a mesma composição filtrada da
  apresentação, sem uma segunda aplicação do filtro de adaptação.
- Uma nova etapa gráfica deve ser registrada neste documento com sua posição
  na ordem canônica e seu critério de cache.

## 5. Backend OpenGL

Arquivos principais:

- `src/video_core/renderer_opengl/renderer_opengl.cpp`.
- `src/video_core/renderer_opengl/renderer_opengl.h`.
- `src/video_core/renderer_opengl/gl_texture_mailbox.cpp`.
- `src/video_core/renderer_opengl/frame_dumper_opengl.cpp`.
- `src/video_core/renderer_opengl/post_processing_opengl.cpp`.
- Shaders `opengl_present.frag`, `opengl_present_anaglyph.frag` e
  `opengl_present_interlaced.frag`.

### 5.1 Entrada do frame

`RendererOpenGL::SwapBuffers` é a entrada da apresentação:

1. Salva o `OpenGLState` corrente e aplica o estado do renderer.
2. Chama `render_window.SetupFramebuffer()`.
3. Chama `PrepareRendertarget()`.
4. Chama `RenderScreenshot()`, quando há captura pendente.
5. No caminho normal, chama `RenderToMailbox` para a janela principal e, se
   aplicável, para a janela secundária.
6. Quando o video dumping está ativo, chama `RenderToMailbox` com o layout e o
   mailbox do frame dumper.
7. Finaliza com `EndFrame()` e `rasterizer.TickFrame()`.

No caminho libretro (`HAVE_LIBRETRO`), `SwapBuffers` chama `DrawScreens`
diretamente no framebuffer padrão e depois `render_window.SwapBuffers()`, sem
mailbox.

### 5.2 Aquisição da surface

`PrepareRendertarget` percorre as três entradas de `screen_infos` (topo
esquerdo, topo direito e tela inferior). Quando dimensões ou formato mudam,
`ConfigureFramebufferTexture` recria a textura de tela.

`LoadFBToScreenInfo` tenta `rasterizer.AccelerateDisplay`. Se a surface não
puder ser acelerada, ou se houver color fill, o framebuffer guest é enviado
para a textura de tela com `glTexSubImage2D`. A surface acelerada é reutilizada
enquanto formato e dimensões permanecerem válidos.

### 5.3 Adaptação de janela e composição

`DrawScreens` atualiza a cor de fundo e o shader de apresentação quando
solicitado, define viewport e matriz ortográfica, e desenha as telas conforme
o `render_3d_mode` do layout.

`DrawTopScreen` e `DrawBottomScreen` escolhem a tela ou o olho correto para
cada modo estéreo. O desenho final de cada retângulo acontece em
`DrawSingleScreen` e `DrawSingleScreenStereo`. Essas funções selecionam o
sampler de apresentação:

```cpp
const GLuint sampler = samplers[Settings::values.filter_mode.GetValue()].handle;
```

O índice `0` é nearest e o índice `1` é linear. O sampler é associado à unidade
de textura e aplicado por `OpenGLState::Apply()`. Esse é o ponto atual da
adaptação de janela no OpenGL: o filtro é aplicado por tela/olho durante a
composição.

`ReloadShader` monta o programa de apresentação. Para o modo anáglifo, usa
`anaglyph_shader_name`; para os demais modos, usa `pp_shader_name`. O shader de
pós-processamento é concatenado ao fragment shader de apresentação, portanto
não existe um passe separado de pós-processamento no OpenGL atual.

### 5.4 Destino e mailbox

`RenderToMailbox` obtém um frame livre do `OGLTextureMailbox`, espera as fences
de apresentação anteriores, recria o frame se o layout mudou e chama
`DrawScreens` no FBO de renderização. Em seguida cria `render_fence`, executa
`glFlush` e devolve o frame à fila de apresentação. Não há `glFinish` nem
espera ociosa no caminho normal.

O `OGLTextureMailbox` mantém uma swap chain de frames com filas de livres e de
apresentação. O FBO de renderização e o FBO de apresentação compartilham o
mesmo renderbuffer de cor. O frontend consome os frames pela thread de
apresentação.

### 5.5 Transporte final

`RendererOpenGL::TryPresent` é executado pela thread de apresentação do
frontend. Ele obtém o frame, espera `render_fence` e faz:

```cpp
glBlitFramebuffer(0, 0, frame->width, frame->height,
                  0, 0, layout.width, layout.height,
                  GL_COLOR_BUFFER_BIT, GL_LINEAR);
```

Em seguida cria `present_fence` e executa `glFlush`. Esse blit usa `GL_LINEAR`
de forma independente de `filter_mode`. Quando as dimensões do frame e da
janela diferem, ele escala a composição já pronta; essa é uma segunda
filtragem no transporte final. A implementação futura deve remover essa
segunda aplicação do filtro de adaptação, deixando o transporte apenas copiar
ou apresentar a composição final.

### 5.6 Captura e video dumping

`RenderScreenshot` cria um FBO temporário com renderbuffer `GL_RGB8` nas
dimensões do layout solicitado, chama `DrawScreens(layout, false)`, lê os
pixels com `glReadPixels` e dispara o callback. A captura reutiliza os mesmos
samplers e, portanto, a mesma composição filtrada da apresentação.

O video dumping usa `FrameDumperOpenGL` com um contexto compartilhado e um
`OGLVideoDumpingMailbox`. Durante `SwapBuffers`, a composição filtrada é
renderizada novamente no mailbox do dumper com `RenderToMailbox(...,
flipped=true)`. A `PresentLoop` espera a fence de renderização, lê os pixels
para um PBO e entrega o frame ao `VideoDumper`. O mailbox de dumping preserva
todos os frames, diferentemente do mailbox de apresentação.

### 5.7 Pontos de integração

- Substituir a seleção `samplers[filter_mode]` em `DrawSingleScreen` e
  `DrawSingleScreenStereo` pela seleção do futuro `WindowAdaptationFilter`.
- Manter a aplicação do filtro por tela/olho antes da composição final.
- Reutilizar programas, samplers e destinos intermediários; não compilar
  shaders nem alocar recursos por frame.
- Preservar `OpenGLState`, as fences e o mailbox existentes.
- Não aplicar o filtro de adaptação em `TryPresent`; o blit final deve apenas
  transportar a composição.

## 6. Backend Vulkan

Arquivos principais:

- `src/video_core/renderer_vulkan/renderer_vulkan.cpp`.
- `src/video_core/renderer_vulkan/renderer_vulkan.h`.
- `src/video_core/renderer_vulkan/vk_present_window.cpp`.
- `src/video_core/renderer_vulkan/vk_present_window.h`.
- `src/video_core/renderer_vulkan/vk_swapchain.cpp`.
- `src/video_core/renderer_vulkan/vk_scheduler.cpp`.
- Shaders `vulkan_present.frag`, `vulkan_present_anaglyph.frag` e
  `vulkan_present_interlaced.frag`.

### 6.1 Entrada do frame

`RendererVulkan::SwapBuffers` é a entrada da apresentação:

1. Determina se há janela secundária.
2. Obtém o layout da janela principal.
3. Chama `PrepareRendertarget()`.
4. Chama `RenderScreenshot()`, quando há captura pendente.
5. Chama `RenderToWindow(main_present_window, layout, false)` e, se aplicável,
   renderiza a janela secundária.
6. Se nenhuma tela foi renderizada, submete o trabalho pendente com
   `scheduler.Flush()`.
7. Finaliza com `rasterizer.TickFrame()` e `EndFrame()`.

### 6.2 Aquisição da surface

`PrepareRendertarget` percorre as três entradas de `screen_infos` e chama
`LoadFBToScreenInfo`, que tenta `rasterizer.AccelerateDisplay`. A `ScreenInfo`
resultante contém a imagem e a image view usadas na composição. Color fill é
tratado por `FillScreen`.

### 6.3 Adaptação de janela e composição

`CompileShaders` cria dois samplers de apresentação:

- Índice `0`: linear.
- Índice `1`: nearest.

`PrepareDraw` seleciona o sampler com
`present_samplers[!Settings::values.filter_mode.GetValue()]`. Assim,
`filter_mode=true` usa o sampler linear e `filter_mode=false` usa o nearest.
O descriptor set associa as três image views de tela a esse sampler, e o
render pass da janela é iniciado com o pipeline de apresentação corrente.

`DrawScreens` atualiza a cor de fundo, recarrega o pipeline quando solicitado,
chama `PrepareDraw`, define a matriz ortográfica e desenha as telas de topo,
inferior e adicional. O cursor é desenhado por `DrawCursor` dentro do mesmo
render pass.

`DrawSingleScreen` e `DrawSingleScreenStereo` registram os draws com push
constants. O fragment shader `vulkan_present.frag` amostra
`screen_textures[screen_id]` com o sampler já associado. Esse é o ponto atual
da adaptação de janela no Vulkan: o filtro é aplicado por tela/olho durante a
composição.

`ReloadPipeline` seleciona pipelines embutidos para os modos normal, anáglifo
e entrelaçado. O Vulkan não consome `pp_shader_name` nem
`anaglyph_shader_name`; não há pós-processamento customizado nesse backend.

### 6.4 Destino, scheduler e frames em voo

`RenderToWindow` obtém um frame do `PresentWindow`. Em resize, espera a
apresentação e executa `scheduler.Finish()` antes de recriar o frame. Fora
desses casos excepcionais, o caminho normal não espera a GPU ociosa.

A composição é gravada no frame por `DrawScreens`. Em seguida,
`scheduler.Flush(frame->render_ready)` submete o trabalho e sinaliza o
semáforo de renderização. O frame é então entregue a `window.Present(frame)`.

O `PresentWindow` mantém a swapchain, uma fila de frames livres, uma fila de
frames a apresentar e uma thread de apresentação. Cada frame possui o semáforo
`render_ready` e a fence `present_done`. O `Scheduler` registra e submete os
command buffers, mantém os frames em voo e permite limitar a distância entre a
CPU e a GPU por `LimitFramesAheadOfGpu`.

### 6.5 Transporte final

`PresentWindow::Present` enfileira o frame. A thread de apresentação chama
`CopyToSwapchain`, que adquire a imagem da swapchain e registra as barreiras de
transição de layout.

Quando o blit é suportado, a cópia para a swapchain usa:

```cpp
cmdbuf.blitImage(frame->image, vk::ImageLayout::eTransferSrcOptimal,
                 swapchain_image, vk::ImageLayout::eTransferDstOptimal,
                 MakeImageBlit(frame->width, frame->height, extent.width, extent.height),
                 Settings::values.filter_mode.GetValue() ? vk::Filter::eLinear
                                                         : vk::Filter::eNearest);
```

Quando o blit não é suportado, `copyImage` é usado. O submit espera os
semáforos `image_acquired` e `render_ready`, sinaliza `present_ready` e chama
`swapchain.Present()`.

O uso de `filter_mode` no `blitImage` é a segunda aplicação do filtro de
adaptação no Vulkan, depois da composição em `PrepareDraw`. A implementação
futura deve remover essa segunda aplicação e deixar o transporte final apenas
copiar ou apresentar a composição já filtrada.

### 6.6 Screenshot

`RenderScreenshot` consome o pedido e tenta primeiro
`TryRenderScreenshotWithHostMemory`; se não for possível, usa
`RenderScreenshotWithStagingCopy`. Os dois caminhos renderizam a composição
com `DrawScreens` em uma imagem própria, usando o mesmo render pass e os
mesmos samplers da apresentação, e depois copiam os pixels para o buffer da
captura.

As barreiras, a cópia e a espera explícita existem apenas no caminho de
screenshot; elas não fazem parte do caminho normal de apresentação.

### 6.7 Video dumping e pós-processamento

`RendererVulkan` não sobrescreve `PrepareVideoDumping`. O video dumping é
implementado apenas no backend OpenGL no código atual.

O Vulkan também não possui pós-processamento customizado. Os shaders de
apresentação são embutidos e selecionados por `ReloadPipeline`; as opções
`pp_shader_name` e `anaglyph_shader_name` não são aplicadas nesse backend.

### 6.8 Pontos de integração

- Substituir `present_samplers[!filter_mode]` pela seleção do futuro
  `WindowAdaptationFilter` em `PrepareDraw`.
- Para FSR 1, criar imagens intermediárias e passes EASU/RCAS integrados ao
  `Scheduler` e aos frames em voo, com layouts e barreiras corretos.
- Evitar feedback loop entre a imagem amostrada e a mesma imagem usada como
  color attachment.
- Reutilizar imagens intermediárias por dimensões e formato; não alocar por
  frame.
- Preservar semáforos, fences e frames em voo; não usar `device.waitIdle` no
  caminho normal.
- Não reaplicar o filtro de adaptação no blit para a swapchain.
