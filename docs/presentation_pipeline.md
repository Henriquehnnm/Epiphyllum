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
