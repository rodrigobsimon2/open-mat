# Decompilação da nova cópia

Para retomar o trabalho, começar por [proxima_sessao.md](proxima_sessao.md).
A exportação em massa permanece pausada; o foco atual é validar metadados
e suporte Xenon com referências do mesmo executável e experimentos pequenos.

## Alvo e integridade

UFC Undisputed 3, imagem XDVDFS de 7.838.695.424 bytes.
A partição começa em `0x0fd90000`; foram inventariadas 5.797 entradas,
incluindo 487 diretórios. O inventário e a extração são preparação local,
não evidências emitidas pelo REA.

- ISO SHA-256: `227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd`.
- SHA-1, MD5 e CRC32 calculados coincidem com o README fornecido.
- `default.xex` SHA-256: `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`.
- Nome original declarado: `VEGAS3Xenon_Master.exe`.

Consulte `analysis/evidence/iso_identity.json`, `xex_files.json` e
`analysis/xdvdfs_inventory.json` para valores completos e offsets.

## Preparação e ferramentas

REA conectado: 6.8.0; provedor Ghidra: 12.1.3; JDK: 21.0.13+9.
As instalações principais existentes foram reutilizadas, sem cópias paralelas.
O REA rejeitou a abertura direta de XEX como formato não suportado.

`tools/xex_image.py` decifra o payload AES-CBC e restaura os intervalos de
zeros descritos pela compressão básica. O resultado é uma **imagem de memória**,
não um PE convencional em disco: o mapeamento utiliza RVA, nunca
`PointerToRawData`. O ELF derivado conserva bytes, permissões e endereços das
seções não descartáveis. Seções PE descartáveis são excluídas explicitamente.
O original permanece intacto.

```sh
python3 tools/xex_image.py extracted/default.xex
./tools/test
```

O carregador de análise é ELF32/PowerPC com linguagem Ghidra
`PowerPC:BE:64:64-32addr`, compatível com endereços de 32 bits e registradores
Xenon de 64 bits. Não representa uma conversão de plataforma nem um executável
recompilado. Base `0x82000000`; entrada `0x823c7e68`.

A primeira tentativa excedeu 360 segundos. A execução que produziu pseudocódigo
desativou `Stack`, `PowerPC Constant Reference Analyzer`, `Function ID`,
`Apply Data Archives`, `Decompiler Switch Analysis` e `Call Convention ID`.
Essa seleção fica comprometida no perfil do REA e reduz a cobertura automática.
A linguagem padrão não cobre todas as instruções Xenon/VMX128. Na sessão
em que foi feito este export, a extensão preparada foi recusada pelo REA.
Depois, com aprovação do operador, ela foi instalada em
`Ghidra/Extensions/GhidraXenon`. A linguagem `PowerPC:BE:64:Xenon` decodificou
o controle VMX128. Este export geral **não** foi refeito com ela. Detalhes em
[proxima_sessao.md](proxima_sessao.md).

Os resultados são retomáveis por hash, provedor e perfil; não edite os arquivos
gerados. Consulte os manifestos `analysis/evidence/decompile_pass_*.json` e o
índice `analysis/decompiled/decompile-index.json` para cobertura e falhas.
As primeiras descobertas e falsos positivos estão em [grappling.md](grappling.md).

Referências de formato: [carregador XEX do Xenia](https://github.com/xenia-project/xenia/blob/master/src/xenia/cpu/xex_module.cc),
[estruturas XEX](https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/util/xex2_info.h) e
[XDVDFS no extract-xiso](https://github.com/XboxDev/extract-xiso/blob/master/extract-xiso.c).

## Observações e próximos vínculos

A busca local identificou 294 strings candidatas e 56 caminhos de recursos.
Exemplos: `GROUNDTOPGRAPPLING_MY`, `GROUNDBOTTOMGRAPPLING_MY`,
`CLINCHGRAPPLING_MY`, `UpdateSubmission`, `GRAPPLE_LIST`,
`DAT/modecommon/SimulationSubmissionTable.bin` e `DAT/motion/*.mpc`.
Esses nomes não demonstram implementação, fluxo de execução ou formato interno.

Investigar referências de código, tabelas, estados, entradas e temporização;
só então derivar especificações para Godot. Animações, VFX, SFX e a comparação
visual ainda exigem análise própria e validação pelo operador humano.

## Continuação reproduzível

Configure os caminhos das instalações principais já existentes:

```sh
export REA_CLI_ENTRY=/home/rodrigosimon/.npm/_npx/da7caeae9db9c589/node_modules/rea-agents/scripts/rea.mjs
export GHIDRA_INSTALL_DIR=/home/rodrigosimon/tools/ghidra_12.1.3_PUBLIC
export JAVA_HOME=/home/rodrigosimon/tools/jdk-21.0.13+9
export REA_GHIDRA_STARTUP_TIMEOUT_MS=900000
./tools/decompile --limit 8000
```

O wrapper usa o REA e retoma o journal, verificando os arquivos já exportados.
Ele não chama o Ghidra diretamente. O uso de sockets locais pelo REA precisa
ser permitido no ambiente de execução. As primeiras execuções usaram o
capturador de processos do próprio REA. Na continuação, o CLI iniciou
o Ghidra pelo shell, mas o bridge falhou ao criar seu socket local com
`Operation not permitted`; esse caminho não produziu novas funções.
O prazo de inicialização é configurável; sem
override, permanece em 300.000 ms. Um timeout retornado pelo provedor recomendou
aumentá-lo; a tentativa seguinte usa 900.000 ms, sem mudar o perfil de análise.
O limite do cliente MCP é separado: nesta sessão, a captura foi interrompida
após 450 segundos, mesmo com um prazo maior solicitado para o comando.

Formatação das ferramentas: Black 25.1.0, fixado em `tools/requirements-dev.txt`.
Use `./tools/test` para as 29 verificações, incluindo uma imagem XEX sintética
cifrada de ponta a ponta e a propagação do prazo configurado ao CLI do REA.
Nenhum byte do jogo é necessário para os testes.

## Checkpoint anterior à continuação

Foram preservados e conferidos por SHA-256 **21.679 arquivos de funções**.
Todos têm entrada correspondente no journal; nenhuma divergência foi encontrada.
O último inventário completo do REA identificou 36.081 funções: faltam 14.402.
Os lotes 4 e 5 foram interrompidos e não retornaram manifesto de conclusão.
O índice do último lote concluído pode estar atrás do journal; use o journal
para retomar e `analysis/evidence/decompilation_status.json` para este checkpoint.

Há 347 arquivos com `halt_baddata` e 142 com aviso de recuperação de jump table.
Essas contagens podem se sobrepor. Avisos não devem ser confundidos com falha
de gravação ou validação funcional. O suporte incompleto a VMX128 permanece.

Após a interrupção, `close_binary` retornou `cleanup_incomplete` para três
processos auxiliares cuja identidade o REA não confirmou. Não foi iniciada
outra captura após essa falha naquele momento. Na continuação, `binary_session`
retornou `open=false` e `cleanup_pending=false`; a identidade e a compatibilidade
das instalações foram novamente verificadas antes de iniciar outro lote.

`analysis/evidence/rea_recovered.bundle.json` contém 15 registros de Evidence
retidos, autenticados pelo código de validação do próprio REA, incluindo os
manifestos nativos e capturas preservadas. O bundle de sessão exportado depois
do fechamento está vazio; não substitui os registros retidos. A sessão de
verificação adicional de mapeamento não entregou resultado utilizável.

## Pausa para auditoria da preparação — 23/11/2026

A pedido do operador, a exportação em massa foi pausada. O lote 6 acrescentou
4.703 arquivos antes do timeout do cliente; os lotes 7 e 8 falharam na
preparação pelo shell e o lote 9 foi cancelado. Foram conferidos 26.382 arquivos
por SHA-256, sem divergências ou arquivos fora do journal. O REA informa
`open=false` e `cleanup_pending=false` no checkpoint de auditoria.

O número 36.081 é o inventário histórico do carregamento genérico, não um
total estabelecido de funções do jogo. A leitura da `.pdata` encontrou 47.145
entradas candidatas. A divergência exige validar o carregamento antes de
retomar a exportação. Consulte [auditoria_xex.md](auditoria_xex.md) e
`analysis/preparation_audit/`; os originais e os exports existentes foram
preservados.
