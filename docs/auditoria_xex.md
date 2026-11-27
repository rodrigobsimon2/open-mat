# Auditoria da preparação do Xbox 360 — 23/11/2026

A exportação em massa está pausada por solicitação do operador. A estratégia
anterior priorizou volume enquanto havia limitações conhecidas no carregamento.
O próximo marco deve ser validar a representação do executável e uma amostra
pequena de funções. Aumentar a quantidade de arquivos exportados não resolve
essas limitações.

## Arquivos separados e preservação

| Camada | Arquivos | Papel |
| --- | --- | --- |
| Origem | ISO referenciada em `analysis/evidence/iso_identity.json` | Imagem original; inventário XDVDFS já disponível. |
| Executável original | `extracted/default.xex` | Contêiner XEX2 cifrado; preservado. |
| Imagem decifrada e expandida | `extracted/default.memory.bin` | Bytes da imagem interna, com lacunas de zeros restauradas. Não é um PE convencional em disco. |
| Derivado de análise | `extracted/default.analysis.elf` | Transporta endereços e bytes de 11 seções; não transporta toda a semântica do loader XEX. |
| Cabeçalhos separados | `analysis/preparation_audit/headers/` | Cabeçalhos XEX e PE para inspeção isolada. |
| Seções separadas | `analysis/preparation_audit/sections/` | 13 seções integralmente presentes, incluindo código, dados, `.pdata`, imports, TLS e BINK. |
| Recursos do jogo | `extracted/DAT/` e `extracted/mpc_catalogs/` | Tabelas e contêineres separados do executável; não presumir a mesma criptografia ou compressão. |
| Resultados anteriores | `analysis/decompiled/` | Pseudocódigo e journal preservados, com limitações registradas. |

Não foi fabricado conteúdo para a `.reloc`: seu intervalo declarado não cabe
integralmente na imagem expandida. As seções separadas são cópias para estudo,
com offsets, endereços e hashes em `analysis/preparation_audit/audit.json`.
São artefatos locais de preparação, não Evidence emitido pelo REA.

## Perguntas, verificações e lacunas

**O arquivo enviado ao Ghidra ainda estava cifrado?** Não. O fluxo existente
decifra a chave da imagem e o payload antes de criar o ELF. Nesta auditoria,
refiz a leitura dos cabeçalhos e a decifragem com OpenSSL sem chamar
`tools/xex_image.py`: unwrap AES-ECB de um bloco de 16 bytes, seguido de
AES-CBC do payload e restauração dos zeros. O resultado coincide byte a byte
com `default.memory.bin`. Para um único bloco com IV zero, o CBC usado pelo
decodificador existente produz o mesmo unwrap que ECB. A conferência usa a
mesma biblioteca criptográfica; ainda falta comparação com um extrator externo.

**É necessário LZX neste alvo?** O descritor local declara criptografia 1 e
compressão 1. Há três pares de bytes armazenados/zeros:
`(20283392, 2424832)`, `(65536, 32768)`, `(491520, 0)`.
São 20.840.448 bytes cifrados e 2.457.600 bytes de zeros reconstruídos, gerando
23.298.048 bytes. O template do emoose distingue esse layout por blocos do
layout de compressão normal. Não há indicação de usar LZX para esse descritor.
Fonte: [XEX2OptionalHeaders.bt](https://github.com/emoose/xbox-reversing/blob/master/templates/xbox-360/XEX2OptionalHeaders.bt).

**Os endereços foram deslocados na conversão?** As 11 seções incluídas no ELF
coincidem byte a byte com os intervalos por RVA da imagem decifrada. Base e
entrada coincidem entre os cabeçalhos: `0x82000000` e `0x823c7e68`.
O loader Python do emoose também usa RVA para XEX2 e trata imports pelo
cabeçalho XEX. Decifrar o payload não substitui esse tratamento de imports.
Fonte: [xbox360.py](https://github.com/emoose/xbox-reversing/blob/master/xbox360.py).

**Quais metadados precisam ser utilizados antes da próxima análise?**
O inventário local identificou 557 registros de imports: 202 de `xam.xex`
e 355 de `xboxkrnl.exe`. São 285 ordinais distintos por biblioteca, considerando
as duas bibliotecas em conjunto: 101 e 184, respectivamente. Registros de
ponteiros e thunks não são funções diferentes. Esses dados estão no JSON;
não foram aplicados nomes, protótipos ou patches ao Ghidra nesta auditoria.

O projeto sucessor do emoose, `idaxex`, trata imports, `.pdata` e informação
de depuração, além da decifragem. É uma referência para requisitos do
carregamento via REA/Ghidra; não foi instalado nem executado IDA.
Fonte: [idaxex README](https://github.com/emoose/idaxex/blob/master/README.md).

**O inventário de funções é confiável como total?** Ainda não. Aplicando a
estrutura de registros de 8 bytes usada em `pe_parse_pdata`, obtive 47.145
entradas distintas, com comprimento não nulo e intervalo dentro de seções
executáveis. A contagem inclui diferentes tipos de registro e não demonstra
47.145 funções semânticas independentes. Resultados completos em
`pdata_candidates.json` e `pdata_summary.json`.

Um caso de controle é `0x82e0a610`: `.pdata` descreve
`[0x82e0a610, 0x82e0a790)`, ou 384 bytes. O journal registra apenas
`0x82e0a610–0x82e0a617`, oito bytes. O pseudocódigo para numa chamada a
`0x82efc908` marcada como sem retorno. Isso demonstra uma divergência de
limites que deve ser resolvida antes de confiar no corpo exportado.
O loader de referência também reconhece auxiliares de salvar/restaurar
registradores, incluindo variantes vetoriais.
Fonte: [idaloader.cpp](https://github.com/emoose/idaxex/blob/master/idaloader.cpp#L255).

**Todos os avisos vêm da criptografia?** Não há evidência disso. A decifragem
produz estrutura coerente e a cópia das seções foi conferida. Há uma limitação
documentada da linguagem PowerPC genérica para Xenon/VMX128, além do problema
concreto de limites de funções. Os timeouts e o bloqueio de sockets são
problemas operacionais separados. Não usar esses erros para concluir que os
bytes originais estão corrompidos.

**A integridade completa foi provada?** Não. Assinatura XEX e digests de páginas
ainda não foram verificados. O tamanho expandido é `0x1638000`, o declarado
na segurança é `0x1640000` e o `SizeOfImage` PE é `0x1858600`.
É necessário contabilizar alinhamento e regiões descartáveis/ausentes antes
de preencher qualquer lacuna. O contêiner de análise exclui seções descartáveis
e não prova equivalência com toda a imagem carregada pelo console.

## Sequência proposta antes de retomar a decompilação

1. Confrontar a imagem decifrada com um extrator XEX independente e explicar
   os três tamanhos declarados; manter o original intacto.
2. Definir o carregamento com imports, `.pdata`, TLS, auxiliares MSVC e
   linguagem Xenon adequada. Preservar esses metadados ao usar REA/Ghidra.
3. Validar uma amostra pequena: entrada, um import, um auxiliar de
   registradores, uma função vetorial e `0x82e0a610`. Conferir assembly,
   limites, retorno e parâmetros; definir critérios de aprovação por função.
4. Retomar perguntas de grappling: consumidores de `posTbl`/`posMv`, leitores
   de `SUB_TABL`, estados e temporização. Exportar apenas o que responder às
   perguntas, mantendo observações, inferências e lacunas separadas.

A exportação em massa permanece pausada. A validação visual e de
comportamento do jogo permanece com o operador humano.

## Validação focada concluída após a auditoria

`tools/xex_integrity.py` tornou reproduzível a verificação dos hashes
encadeados de páginas e imports. O algoritmo segue `basefile_verify` e
`read_imports` do [idaxex](https://github.com/emoose/idaxex/blob/master/formats/xex.cpp).
Cada digest de página inclui seus bytes e o descritor de 24 bytes; o digest
esperado vem do cabeçalho ou do descritor anterior. A hipótese inicial de
SHA-1 apenas dos bytes da página, preservada em `page_chain.local.json`, era
inadequada para esse formato e foi substituída pela verificação encadeada.

```sh
python3 -m tools.xex_integrity extracted/default.xex extracted/default.memory.bin novo_relatorio.json
./tools/test
```

Resultado em `analysis/preparation_audit/integrity_verified.json`:
**356/356 páginas e 2/2 tabelas de imports coincidem**. A cauda explícita
de 32.768 zeros completa a última página até `0x1640000` e seu digest também
coincide. Isso valida a consistência dos bytes decifrados com os digests
embutidos; não verifica a assinatura RSA. O `SizeOfImage` PE maior ainda não
autoriza acrescentar conteúdo além da região coberta. Não foi executado um
extrator externo independente nesta etapa.

Foi preparado um experimento com dois recortes da mesma função
`0x82e0a610`, mudando apenas a presença dos bytes dos auxiliares MSVC.
Ambos preservam endereços e foram conferidos contra a imagem original.
Preparação: `analysis/preparation_audit/prepare_control_probe.py`;
execução pelo REA: `analysis/preparation_audit/run_control_probe.sh`.

| Configuração | Corpo reconhecido | Pseudocódigo |
| --- | --- | --- |
| Export geral anterior | 8 bytes | Para em chamada marcada como sem retorno. |
| Recorte sem auxiliares | 384 bytes | Termina em `halt_baddata` por destino ausente. |
| Recorte com auxiliares | 384 bytes | Sem `halt_baddata`; apresenta o caminho de restauração e retorno. |

Evidence dos recortes:
`ev_02fe729813d31fe22648591893990fd336fec6b7fad9776fe7eb21e50f9ff954`
e `ev_706200324eccf91ead8418fcfc950c190000400f54fd10d7460a2deeb074b8ac`.
Os registros completos, assembly, pseudocódigo e comparação estão em
`analysis/preparation_audit/control_probe/`.

O teste controlado demonstra a remoção do erro final ao fornecer os
auxiliares. Não demonstra que acrescentar esses bytes, isoladamente, conserte
o corpo de oito bytes do carregamento geral: os recortes também têm outro
contexto de análise. Permanecem 11 chamadas não resolvidas na variante com
auxiliares, e parâmetros/tipos e comportamento não foram validados.
O processo do experimento saiu com código zero e limpeza confirmada pelo REA.

A suíte tem 23 testes, incluindo corrupção de imagem/imports, encadeamento
de duas páginas e limites da reconstrução da cauda. A leitura das novas
referências e os candidatos de auxiliares estão em
[ferramentas_xenon.md](ferramentas_xenon.md).
