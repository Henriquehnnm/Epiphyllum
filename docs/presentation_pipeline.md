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
