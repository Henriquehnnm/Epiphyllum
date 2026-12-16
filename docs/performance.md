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
fracionados e evitam executar outras cargas durante a captura. O Android usa
um aparelho real; emuladores Android e builds debug não servem como baseline.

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
- nenhum outro programa pesado em execução no desktop;
- Android sem carregador, com bateria entre 40% e 80%, brilho fixo em 50% e
  Wi-Fi/Bluetooth desligados durante a medição;
- 10 minutos de descanso entre capturas Android, para evitar throttling
  térmico; a temperatura da bateria é registrada.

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

Para o Android, a matriz mínima é `OGL-1x` e `OGL-4x`, com os mesmos valores.
O `OGL-4x-full` só entra se o aparelho conseguir manter o cenário sem throttling.

## 5. Ponto fixo e aquecimento

A cena precisa ser idêntica entre execuções:

- usar um save fixo do desenvolvedor e registrar o nome do save e o local;
- não mover a câmera e não abrir menus durante a medição;
- no Xenoblade, usar um ponto de campo com visão ampla (por exemplo, uma save
  em Colony 9 ou Gaur Plain), não a tela-título; o save fixo usado no baseline
  é `monado01` (os slots `monado01/02/03` são idênticos).

Procedimento:

1. Abrir o jogo e carregar o save fixo.
2. Aguardar 30 segundos no ponto fixo para compilar shaders e estabilizar o
   cache. A primeira execução depois de limpar o cache não é baseline.
3. Medir 120 segundos sem interação.
4. Encerrar a emulação imediatamente pelo menu do frontend.
5. Rodar o parser sobre o CSV e registrar o resultado.

O CSV guarda o histórico da sessão inteira. O parser descarta o aquecimento e
a cauda de encerramento com `--last-seconds 120 --trim-tail-frames 5`.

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
  ~/.local/share/epiphyllum-emu/log/2026-12-16-10-00_000400000FFA0000.csv \
  --last-seconds 120 --trim-tail-frames 5 --label OGL-4x-XC
```

Use `--json` para gerar um registro estruturado.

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
- O p50 entre 6,7 e 8,5 ms mostra folga confortável no desktop; o alvo do
  Beta 2 é o Android.

## 9. Metas

As metas finais são definidas depois do baseline do F6.A1 e registradas em
`STATE.md`. A referência inicial é:

- Xenoblade desktop: manter o teto de 60 FPS com 1% low próximo do teto na
  configuração atual (4x + xBRZ + FSR1 + ambient blur);
- Xenoblade Android: jogável de forma estável no moto g15.

## 10. Limitações conhecidas

- macOS não tem hardware local; não entra no baseline do F6.A1.
- Vulkan não entra no baseline do Beta 2; validação adiada para o RC por
  decisão do desenvolvedor.
- Sonic & All-Stars Racing Transformed não entra no baseline do Beta 2; foco
  único no Xenoblade.
- Durante as capturas foi observado um SIGSEGV intermitente na carga do ROM e
  no meio da execução; capturas afetadas são repetidas e o evento é anotado.
- O moto g15 executa Android 15 com GPU Mali; resultados não generalizam para
  Adreno ou para GPUs desktop.
- O Android mede APK release vanilla; builds debug não são comparáveis.
- O frame time gravado exclui a espera de vsync/frame limiter; o FPS exibido no
  overlay pode ser menor quando o vsync está ligado.
- A captura é manual e depende de o desenvolvedor manter a cena e o save
  fixos; qualquer desvio deve ser anotado.
- A máquina de 7,4 GiB de RAM não deve compilar nem executar outras cargas
  durante a captura.
