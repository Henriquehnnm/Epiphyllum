# Licenças e proveniência

Este documento registra o estado legal e de proveniência relevante para o
Epiphyllum Emulator. Ele existe para que uma pessoa que for redistribuir,
auditar ou manter o projeto saiba o que existe, de onde veio e o que ainda está
pendente.

Ele não substitui os textos de licença. Os textos oficiais continuam em
[`LICENSE.txt`](../LICENSE.txt) e em [`misc/licenses/`](../misc/licenses).

## 1. Licença do projeto

O arquivo [`LICENSE.txt`](../LICENSE.txt) contém o texto da **GNU General
Public License versão 3**.

Os arquivos de código preservam avisos históricos herdados. No inventário desta
revisão:

- 912 arquivos em `src/` declaram **GPLv2 ou qualquer versão posterior**;
- 298 arquivos em `src/` declaram **GPLv3 ou qualquer versão posterior**;
- o texto da GPLv2 está em
  [`misc/licenses/gplv2.txt`](../misc/licenses/gplv2.txt).

Isso significa que o estado legal da árvore ainda precisa de uma harmonização
futura. A ação F5.A3 apenas registrou a divergência; nenhum texto legal foi
alterado aqui.

## 2. FidelityFX Super Resolution 1

O Epiphyllum usa o caminho FP32 do **AMD FidelityFX Super Resolution 1** para o
filtro `Fsr1`.

### 2.1 Origem

A vendorização oficial está em
[`externals/fidelityfx-fsr1/`](../externals/fidelityfx-fsr1).

| Item | Valor |
|---|---|
| Projeto upstream | AMD FidelityFX Super Resolution 1 |
| Repositório | `https://github.com/GPUOpen-Effects/FidelityFX-FSR` |
| Commit fixado | `a21ffb8f6c13233ba336352bdff293894c706575` |
| Versão dos cabeçalhos | `1.20210629` |
| Licença | MIT |
| Aviso de copyright | `Copyright (c) 2021 Advanced Micro Devices, Inc. All rights reserved.` |

Arquivos vendorizados:

```text
externals/fidelityfx-fsr1/ffx_a.h
externals/fidelityfx-fsr1/ffx_fsr1.h
externals/fidelityfx-fsr1/license.txt
```

Os SHA-256 conferidos na revisão foram:

```text
f60e2722fcd13989523b9164d776ab382b3692791767f3bf8bb19967f763f3fb  ffx_a.h
93c3922362ea7fc99cbcc698ca30c98de4f8c246d1fbb0b09e015ddef38ce3a5  ffx_fsr1.h
db089274ce766da70f5b7d791029c3486f9f9e27c8c79c652689603d3192e802  license.txt
```

Esses valores correspondem aos documentados em
[`externals/fidelityfx-fsr1/README.md`](../externals/fidelityfx-fsr1/README.md).

### 2.2 Como o código é incorporado

Os arquivos vendorizados ficam no repositório sem virar submódulo. O build lê
esses arquivos e gera o fonte final do shader em tempo de configuração.

Isso está em
[`src/video_core/host_shaders/CMakeLists.txt`](../src/video_core/host_shaders/CMakeLists.txt):

- os cabeçalhos oficiais são lidos de `externals/fidelityfx-fsr1`;
- os wrappers têm o marcador `// FSR1_VENDOR_HEADERS`;
- o CMake substitui esse marcador pelo conteúdo oficial dos cabeçalhos;
- o resultado é um fonte autocontido, sem dependência dinâmica.

Os arquivos vendorizados em disco permanecem inalterados.

### 2.3 Shaders derivados

Os shaders derivados de FSR são:

```text
src/video_core/host_shaders/window_adaptation/opengl_fsr_easu.frag
src/video_core/host_shaders/window_adaptation/opengl_fsr_rcas.frag
src/video_core/host_shaders/window_adaptation/vulkan_fsr_easu.frag
src/video_core/host_shaders/window_adaptation/vulkan_fsr_rcas.frag
```

Esses wrappers:

- declaram que são derivados do upstream vendorizado;
- são distribuídos sob GPLv2 ou qualquer versão posterior;
- incorporam os cabeçalhos oficiais da AMD no fonte gerado.

Os shaders de fallback bilinear:

```text
src/video_core/host_shaders/window_adaptation/opengl_fsr_fallback.frag
src/video_core/host_shaders/window_adaptation/vulkan_fsr_fallback.frag
```

são implementação própria do Epiphyllum e **não** são derivados de AMD.

### 2.4 Compatibilidade de licença

MIT é compatível com GPL. A obra derivada pode ser distribuída sob GPL, desde
que o aviso de copyright e a permissão MIT sejam preservados.

No Epiphyllum, isso é satisfeito por três mecanismos:

1. o texto MIT oficial continua em
   [`externals/fidelityfx-fsr1/license.txt`](../externals/fidelityfx-fsr1/license.txt);
2. os cabeçalhos oficiais são incorporados ao fonte gerado do shader;
3. os wrappers derivados declaram explicitamente a origem.

## 3. Proveniência e atribuição

Epiphyllum é derivado da linhagem Azahar/Citra. A proveniência continua
preservada:

- copyrights históricos e avisos de licença permanecem nos arquivos de código;
- nomes internos, diretórios, classes e alvos não foram renomeados por causa da
  identidade externa do projeto;
- URLs upstream válidas continuam sendo usadas quando necessárias;
- nenhuma URL foi inventada.

Epiphyllum Emulator não é afiliado, endossado ou autorizado pela Nintendo.

## 4. Componentes de terceiros

Cada dependência externa vendorizada mantém sua própria licença e aviso no
próprio diretório. A remoção desses avisos não é permitida.

Pontos conhecidos de proveniência:

- `dist/compatibility_list` é um submódulo ligado ao repositório de
  compatibilidade do Azahar e permanece intacto;
- as traduções em `dist/languages/` preservam os textos das strings de origem;
- dependências de build como libctru e devkitPro não fazem parte do emulador
  publicado e mantêm suas próprias licenças.

## 5. Revisão executada

Revisão feita em 2026-12-13 para a ação F5.A3.

Itens conferidos:

- texto MIT de `externals/fidelityfx-fsr1/license.txt`;
- SHA-256 dos arquivos vendorizados;
- commit fixado e versão do cabeçalho;
- incorporação dos cabeçalhos em
  `src/video_core/host_shaders/CMakeLists.txt`;
- avisos GPL dos shaders derivados;
- preservação da atribuição Azahar/Citra no código e na documentação.

## 6. Dívidas legais registradas

- Harmonizar a licença da árvore: o projeto tem `LICENSE.txt` em GPLv3 e muitos
  arquivos com GPLv2+.
- Decidir o tratamento do submódulo `dist/compatibility_list`, que aponta para
  o repositório do Azahar.
- Concluir a identidade de distribuição de Android e macOS na F5.A7 sem apagar
  avisos legais, proveniência ou compatibilidade.

Este documento precisa ser atualizado sempre que uma dessas afirmações deixar de
ser verdadeira.