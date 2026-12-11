# Sincronização e versionamento com o upstream Azahar

Este documento define como o Epiphyllum mantém sua base derivada do Azahar, como
as divergências são registradas e como as versões são identificadas. Ele
complementa o `AGENTS.md` e o `TODO.md`; não autoriza reescrita de histórico nem
renomeação de código interno.

## 1. Princípios

- **Histórico preservado:** o Epiphyllum é um fork e mantém a proveniência do
  Azahar/Citra. O upstream nunca é reescrito e o branch principal não sofre
  rebase nem force-push.
- **Upstream-first quando aplicável:** correções e melhorias que pertencem ao
  Azahar devem ser enviadas ao upstream primeiro, quando houver disponibilidade
  e a mudança não depender da identidade Epiphyllum. Divergências locais
  inevitáveis entram no registro de divergências.
- **Sincronização por merge:** o upstream é integrado por merge commits, não por
  rebase. Isso mantém a linhagem, permite `git rerere` e evita conflitos
  repetidos.
- **Uma única fonte de verdade:** o branch `master` é a linha do Epiphyllum. O
  conteúdo do Azahar é sempre lido de `upstream/master` ou de uma tag upstream,
  nunca de cópias locais editadas à mão.
- **Atribuição intacta:** apesar da identidade Epiphyllum, copyrights, licenças,
  avisos e URLs do upstream permanecem como estão, conforme o `AGENTS.md`.

## 2. Modelo de branches e remotes

| Nome | Papel |
|---|---|
| `master` | Linha principal do Epiphyllum; recebe merges do upstream. |
| `upstream` | Remote do repositório Azahar (somente leitura). |
| `origin` | Remote do repositório Epiphyllum. |
| `vendor/azahar` | Espelho opcional de tags estáveis do Azahar para consulta offline e comparação. Não recebe desenvolvimento. |
| `sync/azahar-AAAA-MM` | Branch temporário de integração para um ciclo de sincronização. |

Regras:

- `master` só recebe merge do upstream por meio de um branch de sincronização
  revisado e testado.
- Branches de sincronização não são publicados como linha de desenvolvimento e
  são removidos após o merge.
- O remote `upstream` nunca recebe push a partir do Epiphyllum.

## 3. Cadência de sincronização

1. **Semanal:** `git fetch upstream --tags` e revisão do que entrou em
   `upstream/master` (commits, correções de segurança e mudanças de build).
2. **Mensal ou por tag estável:** executar um ciclo completo de sincronização
   quando o Azahar publicar uma tag estável ou houver acúmulo relevante.
3. **Antes de cada release Epiphyllum:** sincronizar com a tag estável mais
   recente do Azahar e registrar a base usada nas notas da release.
4. **Emergência:** correções de segurança ou compatibilidade podem ser
   integradas fora da cadência, com o mesmo processo e registro.

Um ciclo de sincronização não deve misturar a integração do upstream com
mudanças de funcionalidade do Epiphyllum. Se possível, o merge do upstream vem
em um commit próprio, seguido de ajustes de adaptação em commits separados.

## 4. Procedimento de sincronização

```bash
# 1. Atualizar referências
git fetch upstream --tags

# 2. Criar o branch do ciclo a partir da linha principal
git switch -c sync/azahar-2026-12 master

# 3. Integrar a tag estável ou o master do upstream (merge, nunca rebase)
git merge --no-ff upstream/master
# ou: git merge --no-ff <tag-estavel-do-azahar>

# 4. Resolver conflitos uma única vez e reutilizar com rerere
git config rerere.enabled true
git rerere

# 5. Validar build e testes
cmake --build /caminho/do/build -j3
ctest --test-dir /caminho/do/build --output-on-failure

# 6. Revisar divergências e atualizar o registro (seção 5)

# 7. Levar o resultado para a linha principal
git switch master
git merge --no-ff sync/azahar-2026-12
```

Recomendações:

- Habilitar `git rerere` de forma permanente no clone (`git config --global
  rerere.enabled true`) para reaproveitar resoluções de conflitos entre ciclos.
- Preferir merge de tags estáveis a `upstream/master` para releases; usar
  `upstream/master` apenas em ciclos de acompanhamento.
- Nunca usar `git rebase`, `git commit --amend` ou `git push --force` no
  `master` compartilhado.
- Se o merge do upstream for grande demais, dividir a integração por área
  (build, core, vídeo, frontend) em commits de adaptação, mantendo o merge do
  upstream como commit separado.
- Executar a validação visual e de performance proporcional ao que o upstream
  alterou, registrando limitações em `STATE.md`.

## 5. Registro de divergências

Toda divergência intencional do Epiphyllum em relação ao Azahar deve ser
rastreável. O registro abaixo é vivo e deve ser atualizado no mesmo commit que
introduz ou remove uma divergência.

| Área | Divergência | Motivo | Status no upstream | Referência |
|---|---|---|---|---|
| Identidade | Nome e identidade visual Epiphyllum (F5.A0) | Identidade própria do fork | Não aplicável | `TODO.md` F5.A0 |
| Vídeo | Filtro de adaptação de janela e FSR | Qualidade visual do fork | Divergente | `docs/presentation_pipeline.md` |
| Vídeo | Ambient blur e parâmetros temporais | Qualidade visual do fork | Divergente | `docs/presentation_pipeline.md` |
| Captura | `RequestScreenshot` com `is_secondary` | Composição correta da janela secundária | Candidato a upstream | `STATE.md` F4.A2 |
| Governança | Documentos `AGENTS.md`, `TODO.md`, `STATE.md` | Workflow do fork | Não aplicável | `AGENTS.md` |

Regras do registro:

- Uma linha por divergência funcional relevante, não por arquivo.
- "Status no upstream" deve indicar: `enviado`, `aceito`, `recusado`,
  `candidato a upstream`, `divergente` ou `não aplicável`.
- Divergências que forem para o upstream devem citar o link do PR/issue.
- Divergências que deixarem de existir devem ser removidas no mesmo commit da
  remoção, com o motivo registrado em `STATE.md`.

## 6. Versionamento

- As releases do Epiphyllum usam **SemVer** (`MAJOR.MINOR.PATCH`) e a tag
  `epi-vX.Y.Z`. Exemplo: `epi-v1.0.0`.
- Tags do Azahar são preservadas como vieram do upstream. Elas não são
  renomeadas nem reaproveitadas.
- Cada release Epiphyllum deve registrar no corpo da release:
  - a tag ou o commit do Azahar usado como base;
  - o intervalo de commits do upstream integrado;
  - as divergências relevantes e limitações conhecidas.
- `MAJOR` muda em quebras de compatibilidade de dados/configuração ou de
  identidade de distribuição; `MINOR` em funcionalidades; `PATCH` em correções.
- Antes de uma release, o `CHANGELOG` (quando existir) deve citar a base do
  upstream e as migrações necessárias.

Exemplo de mapeamento de base:

| Release Epiphyllum | Base Azahar | Observação |
|---|---|---|
| `epi-v0.x` (Beta 1) | tag estável registrada no `STATE.md` | Identidade Epiphyllum a partir da F5.A0 |

## 7. Estratégia de conflitos

- Conflitos recorrentes devem ser resolvidos uma vez e reutilizados com
  `rerere`; a resolução é registrada no commit de merge.
- Conflitos que revelem uma divergência nova entram no registro da seção 5.
- Não "resolver" conflito descartando mudanças do upstream sem análise; se a
  mudança do upstream não se aplica, registrar o motivo.
- Ajustes de adaptação devem ser commits separados do merge para facilitar
  auditoria e reversão.

## 8. Segurança, dados e compatibilidade

- Sincronizações não podem quebrar a leitura de dados existentes: configurações,
  NAND, saves e caches devem continuar válidos.
- Renomeações de chaves persistidas ou de `EMU_DATA_DIR` exigem migração com
  fallback para o caminho legado, conforme o `AGENTS.md`.
- Nenhum dump, ROM, save, credencial ou dado de usuário entra em commits ou
  artefatos de sincronização.
- Mudanças do upstream em formato de dados devem ser validadas com arquivos
  reais antes da release.

## 9. Validação e critérios de pronto do ciclo

Um ciclo de sincronização está pronto quando:

1. O merge do upstream foi feito sem reescrever histórico.
2. O build completo e a suíte de testes passam (ou as limitações estão
   registradas em `STATE.md`).
3. As divergências tocadas pelo upstream foram revisadas e o registro está
   atualizado.
4. A base do upstream está registrada no `STATE.md` e, em releases, nas notas.
5. A validação visual/performance aplicável foi executada ou registrada como
   limitação.

## 10. Rollback

- Um ciclo problemático pode ser revertido com um merge de reversão
  (`git revert -m 1 <merge>`), preservando o histórico.
- Não usar `git reset --hard` no `master` publicado nem force-push.
- Em caso de release com regressão grave, publicar uma correção `PATCH` sobre a
  última tag estável em vez de reescrever a tag.
- O último estado bom é sempre identificável por uma tag `epi-vX.Y.Z` e pelo
  registro da base do upstream no `STATE.md`.
