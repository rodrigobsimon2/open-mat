# Ferramentas Xenon e revisão do caminho de análise

**Retomada atualizada:** [proxima_sessao.md](proxima_sessao.md) registra os
snapshots fixados, a comparação ampliada e os três controles no REA/Ghidra.
Na continuação, o snapshot do MrJeff20 documentou o mesmo SHA-256 do nosso
XEX; a conferência do UFC3ReX passou de oito para **61/61 ponteiros**.
Os resultados completos estão em `analysis/preparation_audit/reference_comparison/`
e `analysis/preparation_audit/reference_probe/`. Os números menores abaixo
registram a primeira etapa da investigação.

Referências lidas em 23/11/2026. Esta é uma avaliação documental e uma
comparação local de padrões; nenhum desses recompiladores foi instalado ou
executado nesta etapa. O objetivo continua sendo entender as mecânicas para
um protótipo Godot. Um port completo do UFC Undisputed 3 não foi estabelecido
como requisito nem demonstrado como viável.

## Aplicação ao projeto

| Ferramenta | Contribuição relevante | Limite para nosso objetivo |
| --- | --- | --- |
| XenonAnalyse / XenonRecomp | Análise de limites e jump tables; tradução PPC para C++; configuração dos auxiliares de registradores. | A tradução mantém operações de máquina, exige runtime e não recupera automaticamente modelos de gameplay. |
| ReXGlue | Pipeline que usa imports, millicode, `.pdata`, exceções e validação de branches; runtime com serviços e dispositivos do console. | É experimental; compatibilidade depende do jogo. A documentação não prova compatibilidade com este XEX. |
| XEO3 Recomp Kit | Outra arquitetura de execução: recompila o programa para uma DLL e usa arquivos de dados do disco com o ambiente XEO3. | Requer Windows, ferramentas específicas e arquivos externos do ambiente de retrocompatibilidade. |
| REA + Ghidra | Pseudocódigo, assembly, referências e evidências de funções selecionadas. | O carregamento genérico usado anteriormente ainda precisa representar corretamente os metadados Xenon. |

Fontes primárias: [XenonRecomp](https://github.com/hedge-dev/XenonRecomp),
[pipeline ReXGlue](https://docs.rexglue.com/codegen/codegen-pipeline/),
[arquitetura ReXGlue](https://docs.rexglue.com/),
[XEO3 Recomp Kit](https://github.com/fxceless/xeo3-recomp-kit).

O resultado mais útil da leitura é a prioridade dos metadados: os auxiliares
de salvar/restaurar registradores não devem virar funções comuns com efeitos
ou propriedades de retorno inferidos incorretamente. A documentação do
XenonRecomp descreve configuração explícita para eles. ReXGlue registra
imports, millicode e `.pdata` antes de descobrir e validar os branches.
Essa ordem responde diretamente aos problemas observados no nosso export.

## Oito candidatos encontrados neste executável

Comparei os padrões documentados no XenonRecomp com os bytes da imagem
decifrada, procurando apenas endereços alinhados dentro de seções executáveis.
Cada padrão teve uma única ocorrência:

| Auxiliar candidato | Endereço |
| --- | --- |
| `savegprlr_14` | `0x82efc8d0` |
| `restgprlr_14` | `0x82efc920` |
| `savefpr_14` | `0x82efd180` |
| `restfpr_14` | `0x82efd1cc` |
| `savevmx_14` | `0x82efd430` |
| `restvmx_14` | `0x82efd6c8` |
| `savevmx_64` | `0x82efd4c4` |
| `restvmx_64` | `0x82efd75c` |

Proveniência, padrões e hash da imagem em
`analysis/preparation_audit/xenonrecomp_candidates.json`. A correspondência
de prefixos seleciona candidatos; não prova o corpo completo ou a ABI.
As entradas vetoriais podem cair dentro de intervalos maiores descritos na
`.pdata`, portanto não basta criar uma função independente para cada uma.

## Projetos do próprio UFC Undisputed 3

A busca específica pelo título encontrou referências mais diretas que o
exemplo de wrestling citado abaixo:

- [UFC3ReX](https://github.com/360recomper/UFC3ReX): projeto ReXGlue com
  [manifesto](https://github.com/360recomper/UFC3ReX/blob/main/ufc3_manifest.toml),
  [entradas adicionais de funções](https://github.com/360recomper/UFC3ReX/blob/main/config/functions.toml)
  e patches de runtime próprios.
- [Unchallenged3](https://github.com/automoto/Unchallenged3): outro projeto
  ReXGlue para o mesmo jogo, com
  [overrides de análise](https://github.com/automoto/Unchallenged3/blob/main/config/u3_rexglue_overrides.toml).
- [UFC3MONS](https://github.com/monscriser/UFC3MONS): projeto que descreve
  variantes Windows/Linux e diferencia configurações Original e Reborn.
- [ufc_undisputed_recomp](https://github.com/MrJeff20/ufc_undisputed_recomp):
  trabalho experimental baseado em XenonRecomp, útil para investigar adaptações
  de instruções; o progresso descrito pelo autor não foi reproduzido aqui.

Como primeira conferência de correspondência, selecionei oito pares de
endereços de ponteiros/destinos anotados em `UFC3ReX/config/functions.toml`.
**Os oito coincidiram com a imagem local**. Resultado em
`analysis/preparation_audit/ufc3rex_pointer_comparison.json`.
Isso sustenta correspondência de layout nesses pontos. Não estabelece
igualdade integral dos XEX: o SHA-256 do executável externo ainda não foi
confirmado. Nenhum patch ou hook de terceiros foi aplicado.

Esses projetos passam a ser a primeira fonte de comparação de configurações
e correções. A decisão é reutilizar conhecimento verificável, confrontando
endereços e bytes localmente antes de transplantar configurações. Seus estados
de execução são relatos dos respectivos autores; não houve validação humana
ou execução local desses ports.

## O que muda na próxima validação

1. Usar esses oito candidatos como referências explícitas, incluindo as
   entradas internas usadas por `0x82e0a610` (`0x82efc908` e `0x82efc958`).
2. Conferir primeiro os manifestos e overrides dos projetos do próprio UFC.
   Confrontar seus pontos de entrada com `.pdata` e evidências focadas do
   REA/Ghidra. XenonAnalyse fica como candidato para uma análise independente
   adicional de limites e jump tables, sem exigir um port completo como marco.
3. Avaliar suporte às instruções VMX128 presentes nesses intervalos antes
   de interpretar funções vetoriais do jogo.
4. Se a investigação exigir execução instrumentada, avaliar ReXGlue como
   runtime de pesquisa e registrar serviços ausentes. A geração de C++ por
   si só não demonstra que o jogo inicia ou mantém comportamento equivalente.

A CLI atual do ReXGlue documenta `codegen` por binário; `--target` seleciona
módulos DLL e ainda processa o executável de entrada. Não é um filtro de uma
única função. Portanto, não usar essa opção como se limitasse o experimento
ao nosso controle de 384 bytes. Fonte: [CLI oficial](https://docs.rexglue.com/reference/cli/).

O XEO3 Kit fica como alternativa de execução futura: seus requisitos incluem
Windows x64, LLVM específico e arquivos do ambiente de retrocompatibilidade,
que não estão estabelecidos neste workspace Linux. Não é um substituto
imediato da preparação já validada. Fonte: [requisitos do kit](https://github.com/fxceless/xeo3-recomp-kit#what-you-need).

## Como usar os catálogos encontrados

[awesome-rea-games](https://github.com/HaozheH3/awesome-rea-games) e a
[lista Held Games](https://heldgames.com/guides/xbox-360-recompiled-games-list)
servem para descobrir projetos e chegar aos respectivos repositórios. A
[página Retro Reversing](https://www.retroreversing.com/xbox360) aponta para
o kit XEO3 e distingue esse caminho do XenonRecomp.

Um exemplo próximo por categoria de jogo é
[SVR2011-Recomp](https://github.com/shaneomac1337/SVR2011-Recomp): seu README
descreve ReXGlue, manifestos adicionais de funções e ajustes de runtime.
Pode orientar a organização do trabalho, mas não prova compartilhamento
de engine, formatos de recursos ou compatibilidade com UFC Undisputed 3.
