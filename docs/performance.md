# Epiphyllum Emulator — Protocolo de desempenho

Este documento define como medir o desempenho do emulador durante o Beta 2. O
objetivo é separar custo de configuração gráfica de ineficiência do emulador,
com números reproduzíveis para o jogo-alvo:

- **Xenoblade Chronicles 3D** (um dos jogos mais pesados do New 3DS, escolhido
  como referência única do Beta 2).

Sonic & All-Stars Racing Transformed fica fora do baseline por decisão do
desenvolvedor (16/12/2026); o foco é o Xenoblade.

O Beta 2 é exclusivamente de desempenho. Qualidade visual avançada, upscaling
neural e novos filtros pertencem ao Beta 3 (F8/F9).

## 1. Hardware de referência

| Plataforma | Especificação |
|---|---|
| Desktop | Intel Core i5-1135G7 (4 núcleos, 8 threads, 2.4–4.2 GHz), Intel Iris Xe Graphics (GT2), 7,4 GiB de RAM, Fedora Linux 45, kernel 7.3.8 |
| Android | moto g15 (`lamu`), MediaTek MT6769V/CB, 3,6 GiB de RAM, Android 15, GPU Mali |

O desktop é limitado por CPU e por memória: 7,4 GiB de RAM obrigam builds
fracionados e evitam executar outras cargas durante a captura. O Android ficou
fora do baseline do Beta 2 por decisão do desenvolvedor (2026-12-16): o moto
g15 não sustenta resolução nativa nos jogos-alvo. A linha Android permanece
como referência para fases futuras; emuladores Android e builds debug não
servem como baseline.

## 2. Build de referência

- Desktop: build **Release** existente em
  `/home/henrique/Projetos/build/epiphyllum`, configurado com
  `ENABLE_LTO=OFF` e `ENABLE_NATIVE_OPTIMIZATION=OFF`.
- Android: **APK release vanilla** (`org.epiphyllum.emu`), não debug.
- O commit de origem do binário deve ser registrado em cada captura.
- Mudanças de flags (`LTO`, `-march=native`, PGO) são medidas como variação
  própria, nunca misturadas com uma mudança de código.
- O build Android local segue a regra de segurança da máquina:
  `CMAKE_BUILD_PARALLEL_LEVEL=1`, `nice -n 15` e no máximo 2 workers do Gradle.

## 3. Configurações fixas

Fora do que o cenário varia explicitamente, a captura usa:

- frame limit `100` (60 FPS) e vsync **desligado**;
- áudio ligado, New 3DS ligado e demais opções nos defaults;
- nenhum outro programa pesado em execução no desktop.

A captura Android está fora do escopo do Beta 2. Se voltar em uma fase futura,
ela deve usar APK release vanilla, bateria entre 40% e 80%, brilho fixo em 50%,
Wi-Fi/Bluetooth desligados e 10 minutos de descanso entre capturas para evitar
throttling térmico.

Vsync ligado é um cenário de apresentação separado e não entra na matriz
principal: ele limita o FPS e esconde o custo real de frame.

## 4. Matriz de cenários

Cada cenário é executado para o Xenoblade.

| ID | Backend | Resolução | Texture Filter | Adaptação | Ambient Blur |
|---|---|---|---|---|---|
| `OGL-1x` | OpenGL | 1x | None | Bilinear | Off |
| `OGL-2x` | OpenGL | 2x | None | Bilinear | Off |
| `OGL-4x` | OpenGL | 4x | None | Bilinear | Off |
| `OGL-4x-full` | OpenGL | 4x | xBRZ | FSR1 | On |

`OGL-1x` é o cenário de controle: se ele já ficar abaixo de ~30 FPS, o gargalo
é CPU/emulação e não a GPU. `*-4x-full` reproduz a configuração atual do
desenvolvedor e serve para medir o custo dos filtros sobre `*-4x`.

Por decisão do desenvolvedor (16/12/2026), os cenários Vulkan (`VK-1x`,
`VK-4x`, `VK-4x-full`) ficam adiados para o RC. O baseline do Beta 2 é 100%
OpenGL; resultados Vulkan não são coletados antes da fase de release candidate.

A captura Android está fora do escopo do Beta 2; a matriz acima é executada
somente no desktop.

## 5. Movimento fixo e aquecimento

O gargalo aparece em movimento: a cena parada esconde o travamento real. Por
isso o ponto fixo é um **trajeto de movimento gravado** em um movie de TAS
(`.ctm`):

- save fixo: `monado01` (os slots `monado01/02/03` são idênticos), em um ponto
  de campo do Xenoblade, não a tela-título;
- o trajeto é gravado uma única vez com `--movie-record` e reproduzido com
  `--movie-play` em todas as capturas, incluindo a carga do save;
- durante a gravação, mova o personagem e a câmera de forma que o movimento
  represente o jogo real (corridas, giros de câmera, mudança de área); evite
  menus;
- a gravação precisa ter pelo menos ~3 minutos de movimento depois da carga do
  save.

Procedimento de captura:

1. Preparar o cenário no perfil isolado (limpa `shaders/` e aplica a matriz).
2. Abrir o jogo com `--movie-play` apontando para o `.ctm` gravado; o movie
   conduz boot, carga do save e movimento.
3. Aguardar o diálogo **Playback Completed** (o emulador pausa sozinho).
4. Fechar o emulador pelo caminho normal da janela (Alt+F4), para o
   `PerfStats` gravar o CSV.
5. Rodar o parser com `--last-frames 7200 --trim-tail-frames 5`: a janela são
   os últimos 120 s de movimento do movie (7200 frames a 60 FPS), idênticos
   entre cenários e builds.

O CSV guarda o histórico da sessão inteira, mas a janela é selecionada por
**contagem de frames**, não por tempo de trabalho: assim a mesma sequência do
movie é comparada mesmo quando o desempenho muda. A seleção por
`--last-seconds` serve apenas para capturas manuais sem movie.

**Sincronização do movie (corrigida na F6.A1.M6).** O `.ctm` grava uma
sequência única de `ControllerState` de tipos misturados. Os estados de
dispositivo (touch, acelerômetro, giro, `IrRst`, `ExtraHidResponse`) vêm de
polling dirigido pelo guest, com cadência diferente entre a sessão de gravação
e a de reprodução; o `Movie::Play` exigia o tipo exato e, no primeiro
descasamento, destruía o alinhamento do stream de movimento inteiro (108 mil
linhas de erro no log do teste de 2026-12-16).

A correção separa as duas naturezas de leitura: o stream por frame usa leitura
alinhada (`ReadAlignedState`, descarta estados de outros tipos e conta o
resync) e os dispositivos usam leitura exata não destrutiva (`ReadExactState`,
consome somente quando o próximo estado é do tipo esperado, mantendo o valor
anterior). Gravação e formato do arquivo permanecem idênticos, então movies de
Citra/Azahar continuam legíveis. O log passou a ter um aviso único por movie em
vez de uma linha de erro por frame.

A validação ponta a ponta (gravar o trajeto e repetir duas vezes, comparando o
log e a janela de frames) fica para a F6.A1.M5; até ela, a captura de movimento
manual continua sendo o caminho garantido.

O perfil isolado limpa o diretório `shaders/` a cada reset de cenário. Toda
captura parte de cache frio, o que mantém a comparação entre cenários e entre
builds determinística. O boot e a carga do save já aquecem o cache; a janela
final de movimento é medida com o cache quente, como no uso real.

## 6. Captura dos frame times

A opção `record_frame_times` grava um CSV no diretório de log:

```text
<XDG_DATA_HOME>/epiphyllum-emu/log/<data>-<hora>_<title_id>.csv
```

No Android, o arquivo fica em `<pasta de dados configurada>/log/`, por exemplo
`/storage/emulated/0/ROMs/3DS/log/`.

No desktop, a opção fica em **Configure → Debug → Record frame times**. No
Android, fica em **Settings → Debug → Record Frame Times**. Em ambos, a chave
também pode ser ligada diretamente no arquivo de configuração:

```ini
[Debugging]
record_frame_times=true
```

O arquivo tem um frame time por linha, em milissegundos, medido pelo
`PerfStats` entre `BeginSystemFrame` e `EndSystemFrame`. Esse tempo **exclui a
espera do frame limiter e do vsync**, portanto representa o custo intrínseco do
frame e é comparável entre execuções.

Limitações do formato atual:

- o arquivo é escrito ao encerrar a emulação; um crash perde a sessão;
- o histórico cobre no máximo uma hora de frames (216000 entradas);
- os cinco primeiros frames são descartados pelo próprio emulador.

O parser é `tools/perf_report.py`:

```bash
python3 tools/perf_report.py \
  ~/.local/share/epiphyllum-emu/log/2026-12-16-10-00_000400000F700100.csv \
  --last-frames 7200 --trim-tail-frames 5 --label OGL-4x-XC
```

Use `--last-seconds S` para capturas manuais sem movie e `--json` para gerar
um registro estruturado.

## 7. Métricas

| Métrica | Definição |
|---|---|
| `mean_fps` | `1000 / média(frame_time_ms)`; equivale a frames por segundo de tempo gravado |
| `p50_ms`, `p95_ms`, `p99_ms` | percentis do frame time, com interpolação linear |
| `1% low` | `1000 / média dos 1% piores frame times` |
| `0.1% low` | mesma definição para os 0,1% piores frame times |
| `stdev_ms` | desvio padrão amostral do frame time |

O `1% low` e o `0.1% low` medem stutter. Um FPS médio alto com lows baixos
indica engasgo, não fluidez.

## 8. Registro de resultados

Cada captura registra:

- cenário, jogo, commit, backend e data/hora;
- caminho do CSV e saída do parser;
- temperatura da bateria no Android, quando aplicável;
- observações de throttling, cache de shader ou erro de driver.

Os resultados consolidados ficam na tabela abaixo. Capturas brutas não são
commitadas; o CSV fica no diretório de log da máquina.

| Data | Jogo | Cenário | mean FPS | 1% low | 0.1% low | Observação |
|---|---|---|---|---|---|---|
| 2026-12-16 | Xenoblade 3D | `OGL-1x` | 129,3 | 33,5 | 14,2 | `02615abb3`, cena `monado01`; max 179,9 ms |
| 2026-12-16 | Xenoblade 3D | `OGL-2x` | 140,5 | 47,9 | 22,4 | `02615abb3`, cena `monado01`; max 68,5 ms |
| 2026-12-16 | Xenoblade 3D | `OGL-4x` | 117,6 | 34,2 | 15,0 | `02615abb3`, cena `monado01`; max 207,9 ms |
| 2026-12-16 | Xenoblade 3D | `OGL-4x-full` | 124,6 | 34,8 | 15,0 | `02615abb3`, cena `monado01`; 1ª tentativa com SIGSEGV, repetida; max 263,2 ms |

O FPS médio é derivado do frame time de trabalho (1000 / média). Com o frame
limit em 100% (60 FPS apresentados) e vsync desligado, o valor representa a
folga de trabalho por frame, não o FPS exibido na tela.

Observações do baseline desktop:

- `OGL-2x` ficou acima de `OGL-1x`; a diferença é ruído de cena/cache, não um
  ganho real — o custo de GPU não é o gargalo nessa cena.
- Os máximos de 180–263 ms e o `0.1% low` baixo indicam engasgos pontuais,
  provavelmente compilação de shader (o perfil isolado recria o cache a cada
  cenário).
- O p50 entre 6,7 e 8,5 ms mostra folga confortável no desktop em cena parada.
- O Android saiu do Beta 2 por decisão do desenvolvedor; o alvo do Beta 2 é
  eliminar os engasgos em movimento no desktop, na configuração real.
- Sessão preliminar de ~56 s na configuração real do desenvolvedor (4x + xBRZ
  + FSR1 + ambient blur, vsync ligado, frame limit 100), com o jogo em
  movimento: máximo de **71,4 ms** (~14 FPS), `0.1% low` de 15,4 FPS e 3348
  frames gravados. O engasgo ocorre com folga média de CPU, o que aponta para
  stall pontual (compilação de shader/textura, coerência de cache) e não para
  falta de GPU. O profiling com `perf` ainda não foi executado
  (`perf_event_paranoid=2`).

## 9. Metas

As metas finais são definidas depois do baseline do F6.A1 e registradas em
`STATE.md`. A referência inicial, com o baseline desktop:

- Xenoblade desktop: manter o teto de 60 FPS com 1% low alto na configuração
  atual (4x + xBRZ + FSR1 + ambient blur); o 1% low do baseline fica entre 33
  e 48 FPS, puxado por engasgos de compilação de shader em cache frio;
- o custo de `OGL-4x-full` deve ficar próximo do `OGL-4x`, sem penalidade
  relevante dos filtros;
- Android: fora do escopo do Beta 2.
- Xenoblade desktop, configuração real do desenvolvedor, em movimento: nenhum
  frame acima de ~20 ms (fim das quedas para a casa dos 10 FPS observadas);
  a sessão preliminar registrou máximo de 71,4 ms como referência do defeito.

## 10. Limitações conhecidas

- macOS não tem hardware local; não entra no baseline do F6.A1.
- Vulkan não entra no baseline do Beta 2; validação adiada para o RC por
  decisão do desenvolvedor.
- Sonic & All-Stars Racing Transformed não entra no baseline do Beta 2; foco
  único no Xenoblade.
- O Android não entra no baseline do Beta 2; o moto g15 não sustenta resolução
  nativa nos jogos-alvo.
- Durante as capturas foi observado um SIGSEGV intermitente na carga do ROM e
  no meio da execução; capturas afetadas são repetidas e o evento é anotado.
- O frame time gravado exclui a espera de vsync/frame limiter; o FPS exibido no
  overlay pode ser menor quando o vsync está ligado.
- A captura é manual e depende de o desenvolvedor manter a rota e o save
  fixos; qualquer desvio deve ser anotado.
- O playback de movie estava indisponível por dessincronia do stream;
  a F6.A1.M6 corrigiu a leitura e a validação ponta a ponta fica para a M5
  (veja a seção 5).
- A máquina de 7,4 GiB de RAM não deve compilar nem executar outras cargas
  durante a captura.
