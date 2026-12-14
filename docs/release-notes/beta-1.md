# Epiphyllum Emulator Beta 1

**Tag:** `epi-v0.1.0-beta.1`
**Tipo:** pré-release de código-fonte
**Base upstream:** Azahar `2127.0.1`
**Commits desde a base:** 189
**Repositório:** https://github.com/Henriquehnnm/Epiphyllum

## O que é esta release

Este é o **Beta 1 do Epiphyllum Emulator**, um emulador livre e de código
aberto de Nintendo 3DS. Ele fecha a fase de identidade, documentação,
validação inicial e organização do fork. É uma pré-release de trabalho, não uma
versão final.

Esta release é **somente código-fonte**. Não há binários oficiais anexados.

## Estado real do projeto

- **Desktop:** frontend Qt e build validados em Linux x86_64 no ambiente de
  desenvolvimento.
- **Backends:** OpenGL, Vulkan e software estão presentes.
  - OpenGL é o backend prioritário.
  - Vulkan está em amadurecimento.
  - Software é um caminho de referência em CPU.
- **Testes:** `ctest` aprovou 97/97 testes nesta base, com 5 puladas de
  DSP/áudio.
- **Documentação:** guia de usuário e guia de desenvolvimento versionados.

## Limitações conhecidas

- Não há binários oficiais nesta release.
- Android, GLES e macOS não foram validados localmente; a validação multiplata-
  forma completa é uma ação futura.
- Windows e empacotamento não foram validados localmente neste ciclo.
- A renomeação de distribuição de Android e macOS continua fora do Beta 1.
- Não há promessa de compatibilidade universal; compatibilidade e desempenho
  variam por título, plataforma, hardware e driver.

## Proveniência e licenças

O Epiphyllum deriva da linhagem Azahar/Citra. Copyrights, licenças, atribuições
e proveniência seguem preservados no código.

- Licença do projeto: GNU GPL, conforme [`LICENSE.txt`](../../LICENSE.txt).
- Licenças de terceiros: [`misc/licenses/`](../../misc/licenses) e avisos nos
  arquivos de origem.
- Revisão de licenças e proveniência do FidelityFX FSR 1:
  [`docs/licenses.md`](../licenses.md).

## Como usar

Como esta é uma release de código-fonte, compile a partir do repositório:

```bash
git clone --recursive https://github.com/Henriquehnnm/Epiphyllum.git
cd Epiphyllum
git checkout epi-v0.1.0-beta.1
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

Instruções mais detalhadas estão em
[`docs/development.md`](../development.md).

## Aviso legal

Epiphyllum Emulator não distribui jogos, ROMs, BIOS ou arquivos de sistema.
Use apenas jogos obtidos legalmente e backups criados pelo próprio usuário.

Epiphyllum Emulator não é afiliado, endossado ou autorizado pela Nintendo.
Nintendo 3DS é marca da Nintendo.