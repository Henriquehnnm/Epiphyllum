# AMD FidelityFX Super Resolution 1

Fonte oficial vendorizada para o filtro de adaptação de janela do Epiphyllum.

- Repositório: `https://github.com/GPUOpen-Effects/FidelityFX-FSR`
- Commit fixado: `a21ffb8f6c13233ba336352bdff293894c706575`
- Versão do cabeçalho: `1.20210629`
- Licença: MIT, em `license.txt`

## Arquivos

| Arquivo | Origem |
|---|---|
| `ffx_a.h` | `ffx-fsr/ffx_a.h` |
| `ffx_fsr1.h` | `ffx-fsr/ffx_fsr1.h` |
| `license.txt` | `license.txt` |

SHA-256 dos arquivos no commit fixado:

```text
f60e2722fcd13989523b9164d776ab382b3692791767f3bf8bb19967f763f3fb  ffx_a.h
93c3922362ea7fc99cbcc698ca30c98de4f8c246d1fbb0b09e015ddef38ce3a5  ffx_fsr1.h
db089274ce766da70f5b7d791029c3486f9f9e27c8c79c652689603d3192e802  license.txt
```

Os cabeçalhos não são editados. Os shaders de host incluem o texto oficial em
tempo de build, sem dependência dinâmica e sem alterar a licença do projeto.

## Uso

O Epiphyllum usa o caminho FP32 (`FSR_EASU_F` e `FSR_RCAS_F`):

- EASU faz o upscale espacial adaptativo de 1x até 4x por eixo.
- RCAS aplica o sharpening controlado por `fsr_sharpness`.
- Entradas em escala 1:1 ou downscale não usam FSR; o backend aplica o
  fallback Bilinear.
