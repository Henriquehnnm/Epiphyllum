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

A seleção é feita por `Settings::values.window_adaptation_filter`, com as
opções Nearest, Bilinear, Bicubic, Lanczos e Fsr1. Bilinear é o default.

O filtro é aplicado durante o desenho de cada tela ou olho no layout. Nearest e
Bilinear são amostrados diretamente na composição; Bicubic, Lanczos e Fsr1 usam
um passe intermediário por tela/olho em OpenGL e Vulkan.

A chave booleana `filter_mode` permanece apenas como fonte de migração para
usuários existentes. Ela não controla mais o pipeline: `true` migra para
Bilinear e `false` migra para Nearest quando a nova chave está ausente ou
inválida.

A etapa deve ser aplicada uma única vez por tela/olho, antes da composição
final. O transporte para mailbox ou swapchain não deve reaplicar a escolha do
usuário.

#### 3.2.1 Shaders Bicubic e Lanczos

Os filtros convencionais de passe usam resampling separável por eixo e leem
texels exatos com `texelFetch`, portanto a composição final que amostra o
destino intermediário deve usar o sampler nearest.

- Bicubic: convolução cúbica Catmull-Rom (`a = -0.5`), raio 2 e 4 taps por eixo.
- Lanczos3: sinc com janela Lanczos de raio 3 e 6 taps por eixo.
- Os pesos são normalizados pela soma antes da composição; o kernel é simétrico.
- Taps fora da textura são limitados à borda com `ClampWindowAdaptationTap`.

Os shaders ficam em `src/video_core/host_shaders/window_adaptation/`:

| Arquivo | Backend | Interface |
|---|---|---|
| `opengl_bicubic.frag` | OpenGL/GLES | `color_texture`, `frag_tex_coord`; tamanho via `textureSize` |
| `opengl_lanczos.frag` | OpenGL/GLES | `color_texture`, `frag_tex_coord`; tamanho via `textureSize` |
| `vulkan_bicubic.frag` | Vulkan | sampler em `set=0,binding=0` e push constants compatíveis com `vulkan_present.vert` |
| `vulkan_lanczos.frag` | Vulkan | sampler em `set=0,binding=0` e push constants compatíveis com `vulkan_present.vert` |

Os shaders derivam o tamanho da origem com `textureSize`, o que mantém a leitura
correta também para imagens de color fill ou com escala de resolução diferente
da dimensão nominal do framebuffer. O fragment shader converte `frag_tex_coord`
em coordenada contínua, separa parte inteira e fração, avalia os pesos e
normaliza o resultado.

A implementação de referência dos pesos e do clamp fica em
`src/video_core/window_adaptation_kernel.h`, com testes CPU em
`src/tests/video_core/window_adaptation.cpp`. OpenGL e Vulkan executam os
shaders em um passe intermediário antes da composição final.

#### 3.2.2 FSR 1 (EASU + RCAS)

`Fsr1` aplica o AMD FidelityFX Super Resolution 1 espacial em dois passes de
fragmento sobre alvos RGBA8 intermediários:

1. **EASU** amplia a tela ou olho para a dimensão do destino no layout. O
   shader deriva o tamanho da origem com `textureSize` e recebe a dimensão de
   saída em `o_resolution`.
2. **RCAS** executa o sharpening de contraste no resultado do EASU, no mesmo
   tamanho, e produz a textura amostrada pela composição final.

Os cabeçalhos oficiais `ffx_a.h` e `ffx_fsr1.h` são vendorizados sem edição em
`externals/fidelityfx-fsr1/` e concatenados aos wrappers em tempo de build
(`src/video_core/host_shaders/CMakeLists.txt`). O caminho usado é o FP32
(`FSR_EASU_F` e `FSR_RCAS_F`).

Como os framebuffers do 3DS são armazenados rotacionados 90 graus, o EASU
mapeia sua amostragem alinhada à tela de volta à textura de origem
(`source_rect` e `source_orientation`; uniform no OpenGL, push constant no
Vulkan) e deriva a dimensão lógica de entrada do subretângulo
`display_texcoords` por orientação. A aplicabilidade do FSR e a dimensão
lógica usam `VideoCore::GetWindowAdaptationLogicalSourceSize`, nunca o tamanho
cru da textura. A composição amostra o intermediário 1:1 com sampler nearest;
no OpenGL os intermediários gravam o topo da tela em `t=1` (matriz sem flip),
então os vértices da composição usam V invertido, independentemente de
`layout_flipped`.

A nitidez vem de `Settings::values.fsr_sharpness` (0–200, default 25) e é
convertida em paradas de redução: `fsr_sharpness / 100.0`. `0` desliga a
redução de nitidez e `200` é o máximo suportado. No OpenGL o valor é um
`uniform float fsr_sharpness` do programa RCAS; no Vulkan ele ocupa o último
membro do bloco de push constants (`PresentUniformData`, 116 bytes).

Condições de fallback para Bilinear, definidas em
`VideoCore::IsWindowAdaptationFsrApplicable` e cobertas por testes:

- qualquer dimensão de origem ou destino igual a zero;
- destino menor ou igual à origem em algum eixo (1:1 ou downscale);
- destino acima de 4x a dimensão da origem em algum eixo.

Quando o FSR não se aplica, OpenGL e Vulkan usam o shader fallback
(`opengl_fsr_fallback.frag`, `vulkan_fsr_fallback.frag`) com sampler linear, e
a composição final continua usando o sampler nearest 1:1 sobre o intermediário.
No modo estéreo o fallback é avaliado por olho.

Um dispositivo cujos shaders de adaptação não compilam ou não linkam mantém os
filtros de passe executáveis: no OpenGL `GetWindowAdaptationCapabilities` passa
a reportar `shader_pass = false` e todo filtro de passe resolve para Bilinear.

Os shaders ficam em `src/video_core/host_shaders/window_adaptation/`:

| Arquivo | Backend | Etapa |
|---|---|---|
| `opengl_fsr_easu.frag` | OpenGL/GLES | EASU, `i_resolution`/`o_resolution` |
| `opengl_fsr_rcas.frag` | OpenGL/GLES | RCAS, `fsr_sharpness` |
| `opengl_fsr_fallback.frag` | OpenGL/GLES | Bilinear quando FSR não se aplica |
| `vulkan_fsr_easu.frag` | Vulkan | EASU, push constant `std430` de 116 bytes |
| `vulkan_fsr_rcas.frag` | Vulkan | RCAS, mesmo push constant |
| `vulkan_fsr_fallback.frag` | Vulkan | Bilinear quando FSR não se aplica |

OpenGL cria cinco programas de adaptação (Bicubic, Lanczos, EASU, RCAS,
fallback) e mantém quatro caches de destino: dois para os resultados EASU de
cada tela/olho e dois para os resultados RCAS, com LRU de dois destinos por
dimensão. Vulkan cria cinco pipelines na mesma ordem e um pool de 12 imagens
intermediárias, suficiente para EASU e RCAS distintos por tela/olho no mesmo
frame; o pool marca o frame e nunca reutiliza uma imagem dentro do mesmo frame.

O caminho FP32 exige `highp float`, disponível em GLSL 430 e GLSL ES 3.20, e
`textureGather` para as 12 amostras do EASU. Dispositivos sem GLES 3.2 usam o
fallback do próprio caminho: os shaders não linkam e o filtro resolve para
Bilinear.

### 3.3 Pós-processamento

`Settings::values.pp_shader_name` seleciona um shader de pós-processamento, e
`Settings::values.anaglyph_shader_name` seleciona o shader do modo anáglifo.
No código atual, os dois são consumidos apenas pelo backend OpenGL, onde o
shader é integrado ao fragment shader de apresentação.

Pós-processamento é uma etapa separada da adaptação de janela. Ele atua sobre
a imagem já composta e não deve ser confundido com `TextureFilter` nem com o
futuro `WindowAdaptationFilter`.

### 3.4 Fundo ambiente (`Ambient Blur`)

`Settings::values.ambient_blur` adiciona um fundo desfocado atrás das telas.
Quando desativado — o default — o pipeline permanece exatamente igual: o
fundo continua sendo preenchido com `bg_red`, `bg_green` e `bg_blue`.

A fonte é exclusivamente a tela superior (`screen_infos[0]`). A tela inferior
não contribui para o ambiente, evitando que menus estáticos de baixo poluam o
fundo. Se a textura da tela superior estiver indisponível, a passagem é
ignorada.

A amostragem usa crop em modo **Cover**: calcula a escala necessária para
preencher a janela sem esticar a tela, aplica um overscan adicional de 5% e
só então mapeia para a textura rotacionada do 3DS usando
`display_texcoords` e a orientação do layout.

A pipeline de baixo custo tem quatro passos em alvos RGBA8 de baixa
resolução:

1. amostragem da tela superior para o alvo atual;
2. blur separável horizontal de nove taps;
3. blur separável vertical de nove taps;
4. mistura temporal com o resultado do frame anterior.

O desenho final do fundo aplica escurecimento e dessaturação fixas. O fundo é
desenhado antes das telas; a adaptação de janela e a composição continuam
sendo aplicadas às telas em si, acima do ambiente.

| Configuração | Tipo atual | Default | Etapa | Observações |
|---|---|---|---|---|
| `ambient_blur` | `bool` | `false` | Fundo ambiente | Desativado preserva o comportamento anterior |
| `ambient_blur_dim` | `u32` (35–55%) | `45` | Fundo ambiental | Multiplica a cor do blur; menor escurece mais |
| `ambient_blur_temporal` | `u32` (0–100%) | `90` | Fundo ambiental | Percentual do frame anterior mantido no ambiente |

No OpenGL, `AmbientBlur` mantém duas instâncias, uma para a janela principal
e outra para uma janela secundária, preservando históricos temporais
independentes em janelas separadas. No Vulkan, o backend mantém quatro imagens
ambiente dedicadas e usa barreiras entre escrita em color attachment e leitura
por shader; a passagem final é desenhada dentro do render pass principal, antes
das telas.

### 3.5 Amostragem de textura (`TextureSampling`)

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
| `filter_mode` | `bool` | `true` | Migração (legado) | `true` migra para Bilinear e `false` para Nearest quando a nova chave está ausente ou inválida; não é mais consultada pelo pipeline |
| `pp_shader_name` | `std::string` | `None (builtin)` | Pós-processamento | Consumido apenas pelo OpenGL atualmente |
| `anaglyph_shader_name` | `std::string` | `Dubois (builtin)` | Pós-processamento anáglifo | Consumido apenas pelo OpenGL atualmente |
| `window_adaptation_filter` | `Settings::WindowAdaptationFilter` | `Bilinear` | Adaptação de janela | Nearest=0, Bilinear=1, Bicubic=2, Lanczos=3, Fsr1=4; valor novo válido prevalece, valor novo ausente ou inválido deriva de `filter_mode` no mesmo escopo |
| `fsr_sharpness` | `u32` (0–200%) | `25` | RCAS do FSR 1 | `0` desliga o sharpening; `200` é o máximo; a F3 aplica `fsr_sharpness / 100.0` em `FsrRcasCon` |

`window_adaptation_filter` e `fsr_sharpness` são `SwitchableSetting`s e
respeitam o escopo global e as configurações por jogo do frontend. A F2 passou a
consumir `window_adaptation_filter` na composição por tela/olho e removeu o
checkbox legado da interface Qt. `filter_mode` continua sendo lida e migrada,
mas não é mais ressignificada nem consumida pelo pipeline.

`filter_mode` é uma `SwitchableSetting`, portanto respeita o escopo global e
as configurações por jogo do frontend. A migração para
`window_adaptation_filter` preserva esse comportamento:

- Um valor novo válido e persistido sempre prevalece.
- `filter_mode=false` → `Nearest`.
- `filter_mode=true` → `Bilinear`.
- Chave nova ausente ou inválida → deriva do `filter_mode` do mesmo escopo.
- Ausência do próprio `filter_mode` usa seu default histórico (`true`), que
  produz `Bilinear`.
- Em configuração por jogo, `/use_global=true` herda o valor global sem alterar
  o slot global; um override legado de `filter_mode` gera um override
  equivalente da nova chave.

O Android aplica a mesma resolução no JNI, considerando primeiro a chave nova
no INI por jogo, depois a chave global e, por fim, o `filter_mode` efetivo.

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

## 6. Backend OpenGL

Arquivos principais:

- `src/video_core/renderer_opengl/renderer_opengl.cpp`.
- `src/video_core/renderer_opengl/renderer_opengl.h`.
- `src/video_core/renderer_opengl/gl_texture_mailbox.cpp`.
- `src/video_core/renderer_opengl/frame_dumper_opengl.cpp`.
- `src/video_core/renderer_opengl/post_processing_opengl.cpp`.
- Shaders `opengl_present.frag`, `opengl_present_anaglyph.frag` e
  `opengl_present_interlaced.frag`.

### 6.1 Entrada do frame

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

### 6.2 Aquisição da surface

`PrepareRendertarget` percorre as três entradas de `screen_infos` (topo
esquerdo, topo direito e tela inferior). Quando dimensões ou formato mudam,
`ConfigureFramebufferTexture` recria a textura de tela.

`LoadFBToScreenInfo` tenta `rasterizer.AccelerateDisplay`. Se a surface não
puder ser acelerada, ou se houver color fill, o framebuffer guest é enviado
para a textura de tela com `glTexSubImage2D`. A surface acelerada é reutilizada
enquanto formato e dimensões permanecerem válidos.

### 6.3 Adaptação de janela e composição

`DrawScreens` atualiza a cor de fundo e o shader de apresentação quando
solicitado, define viewport e matriz ortográfica, e desenha as telas conforme
o `render_3d_mode` do layout.

`DrawTopScreen` e `DrawBottomScreen` escolhem a tela ou o olho correto para
cada modo estéreo. O desenho final de cada retângulo acontece em
`DrawSingleScreen` e `DrawSingleScreenStereo`. Essas funções resolvem o filtro
com `VideoCore::GetWindowAdaptationSampler` e selecionam o sampler de
apresentação:

```cpp
const auto adaptation_sampler = VideoCore::GetWindowAdaptationSampler(
    Settings::values.window_adaptation_filter.GetValue(),
    VideoCore::WindowAdaptationCapabilities{});
const GLuint sampler = samplers[static_cast<std::size_t>(adaptation_sampler)].handle;
```

O índice `0` é nearest e o índice `1` é linear, na mesma ordem de
`WindowAdaptationSampler`. Filtros cujo passe ainda não está disponível no
backend resolvem para Bilinear. O sampler é associado à unidade de textura e
aplicado por `OpenGLState::Apply()`. Esse é o ponto da adaptação de janela no
OpenGL para Nearest e Bilinear.

Para Bicubic e Lanczos, `TryDrawAdaptedScreen` e `TryDrawAdaptedScreenStereo`
executam um passe intermediário antes da composição:

1. Uma textura/FBO intermediária é obtida de `AdaptationTargetCache`, indexada
   por tamanho de destino. O cache mantém até dois tamanhos por alvo, com
   evicção LRU, para não realocar em resize alternado.
2. O passe desenha a tela/olho no FBO intermediário com o shader de adaptação e
   o mapeamento de orientação da origem. O intermediário não aplica
   `layout_flipped`; o flip ocorre uma única vez na composição final.
3. O blending é desabilitado apenas durante o passe intermediário e restaurado
   antes do draw final, para não combinar o resultado com dados não
   inicializados nem aplicar a opacidade duas vezes.
4. `RestoreWindowState` restaura viewport, matriz ortográfica e o programa de
   apresentação.
5. A composição desenha o intermediário 1:1 com o sampler nearest, aplicando o
   shader de pós-processamento normalmente.

No modo estéreo de tela única, dois alvos intermediários são mantidos para os
olhos esquerdo e direito e o shader anáglifo/entrelaçado amostra ambos. O
caminho intermediário não adiciona sincronizações, fences ou esperas ociosas.


`ReloadShader` monta o programa de apresentação. Para o modo anáglifo, usa
`anaglyph_shader_name`; para os demais modos, usa `pp_shader_name`. O shader de
pós-processamento é concatenado ao fragment shader de apresentação, portanto
não existe um passe separado de pós-processamento no OpenGL atual.

### 6.4 Destino e mailbox

`RenderToMailbox` obtém um frame livre do `OGLTextureMailbox`, espera as fences
de apresentação anteriores, recria o frame se o layout mudou e chama
`DrawScreens` no FBO de renderização. Em seguida cria `render_fence`, executa
`glFlush` e devolve o frame à fila de apresentação. Não há `glFinish` nem
espera ociosa no caminho normal.

O `OGLTextureMailbox` mantém uma swap chain de frames com filas de livres e de
apresentação. O FBO de renderização e o FBO de apresentação compartilham o
mesmo renderbuffer de cor. O frontend consome os frames pela thread de
apresentação.

### 6.5 Transporte final

`RendererOpenGL::TryPresent` é executado pela thread de apresentação do
frontend. Ele obtém o frame, espera `render_fence` e faz:

```cpp
glBlitFramebuffer(0, 0, frame->width, frame->height,
                  0, 0, layout.width, layout.height,
                  GL_COLOR_BUFFER_BIT, GL_LINEAR);
```

Em seguida cria `present_fence` e executa `glFlush`. Esse blit usa `GL_LINEAR`
como política fixa de transporte, independente do filtro escolhido pelo
usuário. Quando as dimensões do frame e da janela diferem, ele apenas escala a
composição já pronta, que já passou pela adaptação de janela; o transporte não
consulta nem reaplica o filtro de adaptação.

### 6.6 Captura e video dumping

`RenderScreenshot` cria um FBO temporário com renderbuffer `GL_RGB8` nas
dimensões do layout solicitado, chama `DrawScreens(layout, false)`, lê os
pixels com `glReadPixels` e dispara o callback. A captura reutiliza os mesmos
samplers e, portanto, a mesma composição filtrada da apresentação.

O video dumping usa `FrameDumperOpenGL` com um contexto compartilhado e um
`OGLVideoDumpingMailbox`. Durante `SwapBuffers`, a composição filtrada é
renderizada novamente no mailbox do dumper com `RenderToMailbox(...,
flipped=true)`. O dumper usa a instância `dump_ambient`, separada de
`main_ambient` e `secondary_ambient`, para não avançar o histórico temporal da
apresentação duas vezes por swap nem alternar as dimensões do ambient entre a
janela e o vídeo. A `PresentLoop` espera a fence de renderização, lê os pixels
diretamente do frame composto para um PBO, sem um segundo passe de escala, e
entrega o frame ao `VideoDumper`. O mailbox de dumping preserva todos os
frames, diferentemente do mailbox de apresentação.

### 6.7 Pontos de integração

- A seleção por `WindowAdaptationFilter` já está ativa em `DrawSingleScreen` e
  `DrawSingleScreenStereo`; Nearest/Bilinear usam sampler direto e
  Bicubic/Lanczos usam o passe intermediário. Fsr1 ainda resolve para Bilinear.
- Manter a aplicação do filtro por tela/olho antes da composição final.
- Reutilizar programas, samplers e destinos intermediários; não compilar
  shaders nem alocar recursos por frame.
- Preservar `OpenGLState`, as fences e o mailbox existentes.
- Não aplicar o filtro de adaptação em `TryPresent`; o blit final deve apenas
  transportar a composição.

## 7. Backend Vulkan

Arquivos principais:

- `src/video_core/renderer_vulkan/renderer_vulkan.cpp`.
- `src/video_core/renderer_vulkan/renderer_vulkan.h`.
- `src/video_core/renderer_vulkan/vk_present_window.cpp`.
- `src/video_core/renderer_vulkan/vk_present_window.h`.
- `src/video_core/renderer_vulkan/vk_swapchain.cpp`.
- `src/video_core/renderer_vulkan/vk_scheduler.cpp`.
- Shaders `vulkan_present.frag`, `vulkan_present_anaglyph.frag` e
  `vulkan_present_interlaced.frag`.

### 7.1 Entrada do frame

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

### 7.2 Aquisição da surface

`PrepareRendertarget` percorre as três entradas de `screen_infos` e chama
`LoadFBToScreenInfo`, que tenta `rasterizer.AccelerateDisplay`. A `ScreenInfo`
resultante contém a imagem e a image view usadas na composição. Color fill é
tratado por `FillScreen`.

### 7.3 Adaptação de janela e composição

`CompileShaders` cria dois samplers de apresentação, na mesma ordem de
`WindowAdaptationSampler`:

- Índice `0`: nearest.
- Índice `1`: linear.

`PrepareDraw` resolve o filtro com `VideoCore::GetWindowAdaptationSampler` e
indexa `present_samplers` pelo sampler resultante. Filtros cujo passe ainda não
está disponível no backend resolvem para Bilinear. O descriptor set associa as
três image views de tela a esse sampler, e o render pass da janela é iniciado
com o pipeline de apresentação corrente.

Para Bicubic e Lanczos, `DrawScreens` executa um pre-passe antes de
`PrepareDraw`, fora do render pass principal. O pre-passe não registra
`vkCmdSetBlendConstants`: a opacidade é aplicada somente depois, dentro do
render pass da janela.

1. `DrawScreenLayout` é chamado com `adaptation_mode` ativo e enumera as mesmas
   telas/olhos do caminho normal.
2. Cada tela/olho é renderizado em uma `AdaptationImage` do tamanho do
   retângulo de destino, com render pass próprio, pipeline de adaptação e um
   descriptor set de fonte.
3. Até seis imagens são mantidas em cache por tamanho, com reciclagem por frame;
   imagens só são realocadas quando as dimensões mudam.
4. Após o passe, uma barreira de color attachment para shader read garante a
   visibilidade da imagem.
5. `DrawScreens` então chama `PrepareDraw` e repete a enumeração no modo normal;
   cada draw consome a imagem adaptada correspondente e a compõe 1:1 com o
   sampler nearest, com a identidade de textura.

`DrawScreens` atualiza a cor de fundo, recarrega o pipeline quando solicitado,
chama `PrepareDraw`, define a matriz ortográfica e desenha as telas de topo,
inferior e adicional. O cursor é desenhado por `DrawCursor` dentro do mesmo
render pass.

`DrawSingleScreen` e `DrawSingleScreenStereo` registram os draws com push
constants. Sem passe intermediário, o fragment shader `vulkan_present.frag`
amostra `screen_textures[screen_id]` com o sampler já associado. Com passe
intermediário, o draw usa um descriptor set próprio com a imagem adaptada e o
sampler nearest. Esse é o ponto da adaptação de janela no Vulkan: o filtro é
aplicado por tela/olho durante a composição.

`ReloadPipeline` seleciona pipelines embutidos para os modos normal, anáglifo
e entrelaçado. O Vulkan não consome `pp_shader_name` nem
`anaglyph_shader_name`; não há pós-processamento customizado nesse backend.

### 7.4 Destino, scheduler e frames em voo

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

### 7.5 Transporte final

`PresentWindow::Present` enfileira o frame. A thread de apresentação chama
`CopyToSwapchain`, que adquire a imagem da swapchain e registra as barreiras de
transição de layout.

Quando o blit é suportado, a cópia para a swapchain usa:

```cpp
cmdbuf.blitImage(frame->image, vk::ImageLayout::eTransferSrcOptimal,
                 swapchain_image, vk::ImageLayout::eTransferDstOptimal,
                 MakeImageBlit(frame->width, frame->height, extent.width, extent.height),
                 vk::Filter::eLinear);
```

Quando o blit não é suportado, `copyImage` é usado. O submit espera os
semáforos `image_acquired` e `render_ready`, sinaliza `present_ready` e chama
`swapchain.Present()`.

O `blitImage` usa `vk::Filter::eLinear` como política fixa de transporte,
independente do filtro escolhido pelo usuário. A composição já passou pela
adaptação de janela em `PrepareDraw`; o transporte final apenas copia ou
apresenta a composição, sem consultar nem reaplicar o filtro de adaptação.

### 7.6 Screenshot

`RenderScreenshot` consome o pedido e tenta primeiro
`TryRenderScreenshotWithHostMemory`; se não for possível, usa
`RenderScreenshotWithStagingCopy`. Os dois caminhos renderizam a composição
com `DrawScreens` em uma imagem própria, usando o mesmo render pass e os
mesmos samplers da apresentação, e depois copiam os pixels para o buffer da
captura.

As barreiras, a cópia e a espera explícita existem apenas no caminho de
screenshot; elas não fazem parte do caminho normal de apresentação.

### 7.7 Video dumping e pós-processamento

`RendererVulkan` não sobrescreve `PrepareVideoDumping`. O video dumping é
implementado apenas no backend OpenGL no código atual.

O Vulkan também não possui pós-processamento customizado. Os shaders de
apresentação são embutidos e selecionados por `ReloadPipeline`; as opções
`pp_shader_name` e `anaglyph_shader_name` não são aplicadas nesse backend.

### 7.8 Pontos de integração

- A seleção por `WindowAdaptationFilter` está ativa em `PrepareDraw`,
  `DrawSingleScreen` e `DrawSingleScreenStereo`; Nearest/Bilinear usam sampler
  direto e Bicubic/Lanczos usam o pre-passe com imagens intermediárias. Fsr1
  ainda resolve para Bilinear.
- Para FSR 1, criar imagens intermediárias e passes EASU/RCAS integrados ao
  `Scheduler` e aos frames em voo, com layouts e barreiras corretos.
- Evitar feedback loop entre a imagem amostrada e a mesma imagem usada como
  color attachment.
- Reutilizar imagens intermediárias por dimensões e formato; não alocar por
  frame.
- Preservar semáforos, fences e frames em voo; não usar `device.waitIdle` no
  caminho normal.
- Não reaplicar o filtro de adaptação no blit para a swapchain.

## 8. Backend software

`VideoCore::CreateRenderer` seleciona `SwRenderer::RendererSoftware` quando a
API gráfica é `Settings::GraphicsAPI::Software`.

O caminho de apresentação é mínimo:

1. `RendererSoftware::SwapBuffers` chama `PrepareRenderTarget()`.
2. `PrepareRenderTarget` percorre as três telas e chama `LoadFBToScreenInfo`.
3. `LoadFBToScreenInfo` decodifica o framebuffer guest diretamente para
   `ScreenInfo::pixels`, em RGBA e com armazenamento em colunas.
4. `TryPresent` é vazio; o frontend consome `RendererSoftware::Screen`.

O Qt consome essas telas em `GRenderWindow::LoadFramebuffer`, cria uma
`QImage` e a escala com `QImage::scaled` para o retângulo do layout. O libretro
faz amostragem manual no loop de `libretro_window.cpp`. Nenhum dos dois
caminhos consulta `window_adaptation_filter`.

O backend software não aplica `TextureFilter`, não possui composição por
shader, não consome `screenshot_requested` do renderer e não implementa video
dumping. Ele é um caminho de referência e não é o alvo inicial do
`WindowAdaptationFilter` nem do FSR 1. A implementação futura deve manter um
fallback explícito e documentado para esse backend, sem prometer paridade com
OpenGL e Vulkan.

## 9. Captura e video dumping

### 9.1 Screenshots

Os dois backends acelerados renderizam a captura como uma composição
adicional, usando os mesmos samplers e o mesmo filtro de adaptação da
apresentação:

- **OpenGL**: `RendererOpenGL::RenderScreenshot` cria um FBO temporário com
  renderbuffer `GL_RGB8`, chama `DrawScreens(layout, false)`, lê os pixels com
  `glReadPixels` e dispara o callback.
- **Vulkan**: `RendererVulkan::RenderScreenshot` usa
  `TryRenderScreenshotWithHostMemory` ou `RenderScreenshotWithStagingCopy`.
  Os dois caminhos chamam `DrawScreens` em uma imagem própria, com o mesmo
  render pass e os mesmos samplers, e depois copiam os pixels para o buffer da
  captura.

No Qt, `GRenderWindow::CaptureScreenshot` monta o layout com
`Layout::FrameLayoutFromResolutionScale(res_scale, is_secondary)`. As
dimensões do screenshot vêm do fator de resolução selecionado, não do tamanho
atual da janela. O filtro de adaptação continua sendo aplicado por tela/olho
nessa composição.

O `RendererBase::RequestScreenshot` recebe `is_secondary`, para que o backend
componha a captura com o estado da janela capturada. Em OpenGL isso escolhe a
instância de `AmbientBlur` correspondente: `main_ambient` para a janela
principal e `secondary_ambient` para a secundária, preservando históricos
temporais independentes. Sem esse parâmetro, a captura da janela secundária
usaria o histórico da janela principal e o fundo da captura divergiria do fundo
exibido. A seleção anterior é restaurada ao fim da captura.

O backend software não consome `RendererSettings::screenshot_requested`;
portanto, a captura via renderer não é concluída nesse backend.

### 9.2 Video dumping

O video dumping é implementado apenas no backend OpenGL. `FrameDumperOpenGL`
usa um contexto compartilhado e um `OGLVideoDumpingMailbox`. Durante
`SwapBuffers`, a composição filtrada é renderizada novamente no mailbox do
dumper com `RenderToMailbox(..., flipped=true)`. O dumper compõe com a
instância `dump_ambient`, independente da janela principal e da secundária,
para que o histórico temporal e as dimensões do ambient não sejam
compartilhados entre apresentação e vídeo. A `PresentLoop` espera a fence de
renderização, lê os pixels diretamente do frame composto para um PBO, sem
segunda escala, e entrega o frame ao `VideoDumper`.

O mailbox de dumping preserva todos os frames, enquanto o mailbox de
apresentação pode descartar frames antigos. `RendererVulkan` e
`RendererSoftware` não sobrescrevem `PrepareVideoDumping`.

### 9.3 Requisito de consistência

Screenshots e video dumping devem usar exatamente a mesma composição filtrada
da apresentação. Eles não devem aplicar uma segunda vez o filtro de adaptação
nem divergir na escolha de layout, dimensões ou shader. Os testes de F4 devem
cobrir todos os filtros e layouts suportados.

## 10. Transporte final e invariantes

### 10.1 Situação atual

| Backend | Composição | Transporte final | Segunda filtragem |
|---|---|---|---|
| OpenGL | `DrawScreens` com sampler ou passe conforme `window_adaptation_filter` | Mailbox e `TryPresent` com `glBlitFramebuffer(..., GL_LINEAR)` | Não; transporte usa política fixa |
| Vulkan | `PrepareDraw`/`DrawScreens` com sampler ou passe conforme `window_adaptation_filter` | `CopyToSwapchain` com `blitImage` ou `copyImage` | Não; `blitImage` usa `eLinear` fixo |
| Software | Nenhuma composição no renderer | Frontend escala `ScreenInfo::pixels` | Não se aplica |

O OpenGL e o Vulkan aplicam o filtro escolhido uma única vez na composição. O
transporte para mailbox ou swapchain usa uma política fixa (`GL_LINEAR` e
`eLinear`) apenas para escalar a composição final e não reaplica a escolha do
usuário.

### 10.1.1 Evidências da auditoria

- **OpenGL:** `RenderToMailbox` renderiza no frame recriado com
  `layout.width`/`layout.height`; `TryPresent` lê `frame->present` e blita de
  `frame->width`/`frame->height` para `layout.width`/`layout.height` com
  `GL_LINEAR`. Com o layout estável, origem e destino coincidem (1:1). Um
  redimensionamento transitório entre render e present usa a política fixa,
  nunca `window_adaptation_filter`.
- **Vulkan:** `PresentWindow::CopyToSwapchain` recria a swapchain para
  `frame->width`/`frame->height` antes do transporte (fora do Android) e usa
  `MakeImageBlit(frame->width, frame->height, extent.width, extent.height)`;
  a swapchain estável tem o mesmo tamanho do frame, resultando em 1:1. O blit
  usa `vk::Filter::eLinear` fixo e o fallback usa `copyImage`.
- Nenhum dos dois caminhos de transporte chama `DrawScreens`,
  `TryDrawAdaptedScreen`/`PrepareDraw` ou consulta `window_adaptation_filter`.
  O transporte recebe apenas a imagem já composta.

### 10.2 Invariantes para a implementação

1. Aplicar o filtro de adaptação uma única vez por tela/olho, antes da
   composição final.
2. Tratar mailbox e swapchain como transporte puro: copiar ou apresentar a
   composição já filtrada, sem reaplicar a escolha do usuário.
3. Não alocar memória, compilar shaders, criar pipelines ou buscar strings no
   caminho por frame.
4. Reutilizar recursos GPU por backend, formato e dimensões; recriar apenas
   quando uma configuração invalidar o recurso.
5. Não usar `glFinish`, `vkQueueWaitIdle`, `device.waitIdle` ou
   `scheduler.Finish` no caminho normal de apresentação. Esperas explícitas
   são permitidas apenas em captura, resize, teardown ou outros caminhos já
   excepcionais.
6. Preservar o mailbox OpenGL, as fences, o `Scheduler` Vulkan, os semáforos e
   os frames em voo.
7. Em Vulkan, respeitar layouts de imagem, barreiras e o tempo de vida dos
   frames em voo; evitar feedback loop entre uma imagem amostrada e a mesma
   imagem usada como color attachment.
8. Aplicar mudanças de filtro no limite do frame, nunca no meio de um draw.
9. Usar fallback determinístico para Bilinear quando o filtro solicitado não
   puder ser aplicado por formato, dimensões, shader ou capacidade do backend.
10. Manter screenshots e video dumping alinhados à composição apresentada.
11. Manter um caminho definido para o backend software, mesmo que ele não
    receba o filtro extensível ou o FSR 1.
12. Registrar neste documento qualquer nova etapa gráfica, sua posição na
    ordem canônica e seu critério de cache.

### 10.3 Pontos de integração

| Etapa | OpenGL | Vulkan | Software |
|---|---|---|---|
| Aquisição da surface | `PrepareRendertarget` e `LoadFBToScreenInfo` | `PrepareRendertarget` e `LoadFBToScreenInfo` | `PrepareRenderTarget` e `LoadFBToScreenInfo` |
| Adaptação de janela | `DrawSingleScreen` e `DrawSingleScreenStereo` | `PrepareDraw` e shader de apresentação | Não implementada no renderer |
| Composição | `DrawScreens` | `DrawScreens` | Frontend |
| Screenshot | `RenderScreenshot` | `RenderScreenshot` | Não implementado no renderer |
| Video dumping | `FrameDumperOpenGL` | Não implementado | Não implementado |
| Transporte final | `RenderToMailbox` e `TryPresent` | `RenderToWindow` e `PresentWindow` | Escala no frontend |
