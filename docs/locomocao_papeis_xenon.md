# Locomoção em pé e papéis das técnicas no executável Xenon

O alvo é o `default.xex` de UFC Undisputed 3, SHA-256
`39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`.
REA 6.8.0 com Ghidra 12.1.3 e `PowerPC:BE:64:Xenon`. Cada recorte conserva
os bytes e endereços selecionados da imagem de memória; `mapping.json`
registra o SHA-256 do ELF e `decompile_all.json` registra a evidência.
As observações vêm de tabelas, folhas MPC e pseudocódigo estático.

## Locomoção original

O vínculo reproduzível é `action_numbers.json[acno]` →
`acms_records.json[rows][acms_index][0]` → `state_names.json`, com nome de
motion resolvido em `motion_leaves.json`. O campo `acms+0` é a posição
aplicada quando a ação começa (`0x82c5f948`). Grupos presentes no inventário:

| Estado | IDs em `acno` | Folhas | Eventos YATR |
|---|---|---|---|
| `WALK` (1) | 1012–1019, 1500–1507, 1524–1531, 1548–1555, 1572–1579 | `AK100_00..07` | Ciclo 0–45 |
| `WALK` (1) | 1020–1027, 1029–1036 e oito séries de 8 a partir de 1508 | `AM100_00..07` | Ciclo 0–47 |
| `WALK` (1) | 1065–1072 | `AG100_00..07` | Ciclo 0–56 |
| `WALK` (1) | 1152–1159 | `AJ100_00..07` | Ciclo 0–44 |
| `RUN` (6) | 1037–1044 | `AE000_00..07` | Ciclos 72–112, 40–100 ou 70–103 |
| `STEP` (2) | 208–231 | Variantes de `AE140`, `AE100` e `AE120` | Nas folhas presentes, evento 2 entre 31 e 45 |

Essas folhas ficam em `navigation.mpc`; `common_1.mpc` contém também
`AB000_03/05/06/07/08` associados a `WALK`. Na inspeção direta, 0 das 1.497
folhas de `move.mpc` tinham ambos os eventos YATR 0 e 1. Em `common_1.mpc`, 2
das 215 folhas tinham os dois (`AA000_00_A` e `AA600_00_A`).

O decodificador local lê as 501 folhas de `navigation.mpc`. Em 143 folhas,
o cabeçalho usa o campo `0x0218` ou `0x021a`, cujo byte baixo coincide com
as 24 ou 26 trilhas físicas. O bit `0x20` aumenta os descritores de
translação de 24 para 36 bytes e os de rotação de 8 para 16.
`0x822458f8` usa essa largura para localizar os canais. `0x82240da8` confirma
que o campo de rotação adicional é um índice de busca por quadro e que
as chaves principais continuam com quatro bytes. A leitura sequencial
pula os índices. A rotação residual fina continua fora dessa leitura.

| Série | Deslocamento médio horizontal do `Bip` a 60 quadros/s |
|---|---:|
| `AK100` | 1,33–1,54 m/s |
| `AM100` | 1,40–1,91 m/s |
| `AG100` | 0,66–1,15 m/s |
| `AJ100` | 0,31–0,84 m/s |
| `AE000` (`RUN`) | 2,88–5,85 m/s |
| `AE120` (`STEP`) | 1,08–2,08 m/s |

As medidas usam interpolação linear da translação local `Bip` nos limites
YATR 0/1 (0→2 em `STEP`), em cada uma das oito variantes. Para
`AK100/AM100/AG100/AE000`, os vetores no plano começam em −Z (`_00`),
passam por −X (`_02`), +Z (`_04`) e +X (`_06`). Em `AJ100`, `_01` e
`_07` repetem o vetor frontal de `_00`. As taxas são dos clipes amostrados
e servem de referência para confrontar a velocidade no executável.

A resolução `0x82db2068` → `0x82d87218` → `0x82d86ed0` → `0x82d84f90`
passa por `0x82d83d48` e `0x82d84de8`, montando a chave da técnica para
consulta em tabela. A busca por imediatos LS encontrou o caminho paralelo
`0x82dbb2b8` → `0x82dba2b8`. Seu ramo `wdms+0xa == 0x25b` seleciona
variantes direcionais de ações cuja tabela aponta para posturas `HA010`,
`HG010` e outras posições agarradas. Isso delimita esse ramo de LS na busca
pelo controlador em pé.

`0x82e3c7c0` devolve um dos oito descritores de 80 bytes para `RUN`
(`1037 + direção`). Recebe o sentido de espelhamento no segundo parâmetro
e, se ativo, reflete o índice com `[0, 7, 6, 5, 4, 3, 2, 1]`.
`0x82e3cd00` aplica o mesmo espelho, com uma tabela que emparelha as
direções diagonais com as laterais imediatas (`0, 1, 2, 3 → 1037, 1037,
1039, 1039`). `0x82e48918` resolve uma consulta de caminhada usando a
direção de três bits e, na tabela de fallback, outro índice de até quatro
valores no lutador. Os descritores incluem os grupos `1012` (`AK100`),
`1020` (`AM100`) e `1500+` (variações de configuração da caminhada).

`0x82e60470` liga a navegação à entrada ao consultar `lutador+0x426c`,
campos `+0x2ac` e `+0x2b8`, e depois chamar os seletores de `WALK` e `RUN`.
`0x82d7b590` usa um ângulo contínuo obtido por `atan2`, calcula
`i = int(ângulo × 4/π) & 7` e carrega os descritores de `i` e
`(i + 1) & 7` em `lutador+0x56b4/+0x5704` para caminhada e corrida.
`0x82e5aa20` avalia limiares e duração antes de selecionar uma ação de
corrida.

`0x82d7ab48` calcula a fração angular usada pelo par. Lê
`atan2(lutador+0x2c60, lutador+0x2c64)` e soma 2π se o ângulo for menor
que −0,0001 rad. Para `x = ângulo × 4/π`, grava `t = x − (int(x) & 7)`
em `+0x5f74`, com os slots 0 e 1 em `+0x5f71/+0x5f72` e o sinal de
ativação em `+0x5f70`. Se o par secundário estiver ativo, grava o mesmo
`t` em `+0x5f80`, para os slots 2 e 3. O caminho valida descritores de
classe `acms+2` 2 ou 3, presentes em `WALK` e `RUN`. O peso de cada
grupo é gravado à parte por `0x82b9d1e0` (grupos 5 e 6, intervalo 0–1).

`0x82e47bf8` remapeia o ângulo antes da seleção. Dentro de um setor de
45°, a fração `f` passa por `0,5 × (2f)³` para `f < 0,5` e por
`1 − 0,5 × (2 − 2f)³` na outra metade. Quando há um vetor anterior
válido, limita a variação angular usando `DAT_8333b040` em graus.
Um ramo de amortecimento usa um passo de 4°. A fração gravada por
`0x82d7ab48` pertence ao ângulo processado. Seu consumo no cálculo da
translação por quadro, a troca de base e as condições do giro em direção
ao oponente seguem em aberto. `0x82b98c68` liga um grupo a um registro
de 56 bytes na tabela em `lutador+0x6ec0`, um ponto para seguir o
consumidor da mistura.

Os registros do par são as entradas 5 e 6 da tabela de 16 registros de
12 bytes em `lutador+0x5f34`. A etapa em `0x82d7b2b8`–`0x82d7b450`
percorre a tabela junto à lista de reprodutores em `lutador+0x6eec`.
Lê os bytes `+0/+1/+2/+3` e o índice de referência `+8`. O índice 16
resolve o reprodutor principal em `lutador+0x6ee4`. Os índices 0–15
resolvem os reprodutores auxiliares. A etapa chama o método virtual
`+0x50` para sincronizá-los. Os bytes mostram que esse laço pula o
campo `+4` que contém `t`. O consumidor da fração continua em aberto.

O construtor `0x82c22b50` instala a vtable `0x82139950`.
Nessa vtable, `+0x50 = 0x8223d2b8` recebe dois valores temporais,
grava-os em `reprodutor+0x1d0/+0x1cc` e, conforme as flags do destino,
copia canais de pose do reprodutor de referência. O laço de atualização
`0x82b82e08` chama `0x82ba9cd8` → `0x82d7ab48`, depois
`0x82b9bb50` → `0x82d7b468` e por fim o método do lutador `+0x144`.
`0x82d7b468` avança os slots elegíveis pelo passo temporal multiplicado
pelo fator de `0x82b98b18`. Em um ramo com fila de tarefas,
`0x82241188` usa `0x82240658` para despachar o método `+0x24`.

Na vtable do reprodutor, `+0x70 = 0x82c27d58` tem um ajuste angular
condicionado por `lutador+0x668c`. Nos estados 4, 5 e 6, usa o ângulo
em `lutador+0x66c0` como alvo, calculando a diferença normalizada para
`lutador+0x3dbc + reprodutor+0xb60`. Aplica uma rotação à pose de raiz
e atualiza o acumulador. A origem do ângulo-alvo e a relação desse ramo
com o giro durante `WALK`/`RUN` ainda precisam ser rastreadas.
Na vtable do lutador `0x8213c2b8`, `+0x144 = 0x82ca74d8` chama
`0x82c9bcf0` antes das demais etapas de atualização dos lutadores
vinculados. Esse é um ponto para rastrear a translação mundial.

`0x82d89648` usa o primeiro índice direcional (`lutador+0x2c84`) quando
`lutador+0x5640 == 2`. `0x82edf938` consulta parâmetros por estado,
direção e contexto em `DAT_83576fd0`. `0x82d89648` grava esse retorno em
`lutador+0x7448` e o produto de quatro outros fatores em `+0x744c`.
`0x82d8a398` usa `+0x7448` em testes de limiar. Ambos também entram no
cálculo de impacto em `0x82c7a2c8`, portanto esses campos ainda não
estabelecem a velocidade de deslocamento.

## Ator e trilha A/B

- No ramo que consome o comando aceito em `0x82e74ee0`, o jogador que recebeu o
  comando segue como lutador da consulta em `0x82dbf348`, `0x82c5dce0` e
  `0x82ba8618`. Outros ramos de `0x82e74ee0` chamam `0x82ba8618` com outro
  objeto de lutador.
- Em `0x82ba8618`, a consulta da motion passa por `0x82b9cb50` antes de gravar
  o vínculo. O executor recebe `+0x6c64 = 0`; o alvo que passa na validação
  recebe `+0x6c64 = 1` e `+0x6c60 = índice do executor`. O valor `+0x6c64`
  também passa para as rotinas de reprodução. Em `0x82c238a8`, o descritor
  passa pelo método virtual `+0x74` e por `0x82b9cb50` antes de `0x8223dde0`.
- O carregador `0x8223c920` forma a chave de folha `VVR`, com os dígitos
  a partir do índice de variante e `R = 'A' + argumento`. O construtor
  `0x8223c760` instala a vtable `0x82001730`, cujo `+8` aponta a esse
  carregador. No caminho de reprodução `0x82c238a8`, o fluxo do argumento
  aparece nos bytes da imagem de memória. `0x82ba91b8` carrega
  `lutador+0x6c64`, `0x82ba91cc` grava em `sp+0x74`, `0x82c23a0c` carrega
  o mesmo slot em `r6` e `0x8223dde0` repassa o registrador ao método `+8`
  (`0x8223de50`–`0x8223de64`). O seguidor também repassa `+0x6c64` em
  `0x82c64bf0`. Esse caminho liga os papéis de reprodução 0/1 às folhas A/B.
- `0x82b9a478` calcula o papel em execução e pode invertê-lo pelo evento
  `0x92`. `0x82c5f870` percorre eventos do tipo pedido e chama o método
  virtual da motion. Em `jatb`, todos os 175 pares par/ímpar têm o mesmo
  número de ação e diferem apenas pelo bit alto. `0x82c63b10` usa esse bit
  durante a consulta de continuação, com uma exceção que usa o método virtual
  `+0x17c` do lutador.

| Motion | Chave de origem em `wazatbl000` | Técnica | `wdms+0xa` | YATR inverte papel | Azul no clipe, por pose |
|---|---|---|---|---|---|---|
| `HB226` | `C071T4T0` | `C07c12` | 606 | sim | B |
| `HB260` | `C071S0??` | `C07d00` | 607 | não | A |
| `HB261` / `HB262` | `C071S3S0` | `C07d10` / `C07d11` | 607 | não | A |
| `HA264` | `C051S0??` | `C05d00` | 607 | sim | A |
| `59000` | `A000S2S1` e variantes | `A00510` | 607 | não | par simétrico |
| `DB250` | `A060S1??` e variantes | `A07500` | 607 | não | incompatível com idle em pé |

O cruzamento usa `wazatbl000` + `tmlist` + `wdat_records.json` +
`wdms_records.json` + `grappling_catalog.json`. Os quatro primeiros casos
mostram que selecionar pelo papel na origem e aplicar a inversão YATR são
operações distintas. O campo `wdms+0xa` separa o caso `T` dos `S` deste
recorte, mas o mesmo valor 607 cobre ações com e sem inversão. As linhas `S`
podem existir no papel `1` (`C051`, `C071`). `59000` vem de `010900` e os
controladores testam `1000/1010` (R3 e R3 com L1) para a classe 607.
Os botões de face usados atualmente são mapeamentos do protótipo.
`DB250` vem de `A06`/`A07`; sua classificação junto a `NEUTRAL` no gerador
atual vem da origem do grafo e perde essa distinção da chave de comando.
O carregador estabelece a relação entre o papel de reprodução e a letra.
Em `0x82e74ee0`, o campo `lutador+0x5668` faz o ramo da ação pendente
entregar a execução ao oponente. A consulta em `lutador+0x5654` recebe
esse campo na cópia de 80 bytes a partir de `lutador+0x65a0` ou da saída
de `0x82c9e308`. A ligação entre o ID da técnica e o preenchimento do campo
ainda precisa ser provada.

`0x82dc3888` encontra o oponente pelo índice `+0x2ee4`, monta uma consulta
com `0x82dc3758` e grava os 80 bytes diretamente no `+0x65a0` do oponente.
`0x82dc3758` consulta `0x82dbff70` duas vezes, com seletores de papel, e
preserva o campo `+0x14` que o chamador inicializou em zero. Já `0x82dc3d60`
pode copiar a consulta recebida inteira para o `+0x65a0` do lutador passado
pelo chamador.

Para `HB226` (`C07c12`), a entrada de `wdat` aponta para `wdms[577]`,
com `+4 = 601` e `+0xa = 606`. A chamada de `0x82dc7138` para
`0x82dc3888` exige `+4 == 4` ou `+4 == 0x195` (405). O registro da
técnica fica fora desse ramo. `0x82dbff70` escolhe `objeto+8` ou
`objeto+0xc` pelo seletor de papel. Na carga de `wdat` tipo 2,
`0x82ef0e48` popula esses campos a partir de `+0x2c/+0x30`, ambos
`0xffffffff` no registro de `C07c12`. Com os valores desse registro, a
consulta `0x82dc3758` fica sem um ID de ação parceira.

`0x82dcb1e8` tem um ramo que obtém o oponente de um lutador vinculado,
copia o descritor ativo do oponente (`+0x5528`, via `0x82dbee28`) e o
passa a `0x82dc3d60`. O ramo depende do papel em execução retornado por
`0x82b9a478` e do estado do contexto. A identificação do caminho que
despacha `HB226` no executável segue em aberto.

A chave `C071T4T0` tem código de controle `010100` nas 30 tabelas
locais que a incluem, entre as 201 inventariadas. A linha-base
`wazatbl000` tem destino `????????`. Onze tabelas especificam
`C07c1200` ou `C07c1201` (ambas apontam para `HB226` via `C07c12`).
Outras 18 especificam `C07c1000`, `C07c1001` ou `C07c1002`, da
técnica `C07c10` (`HB220`). Uma verificação de `HB226` precisa, portanto,
acompanhar a seleção da técnica efetiva para o lutador, além do comando
e da posição inicial.

O pseudocódigo completo de `0x82ef2718` confirma que a consulta padrão
da tabela monta um descritor de 80 bytes com `+0x14 = 0`. No caminho
`0x82d84de8`, o descritor aceito é copiado inteiro para a saída após
o teste `0x82d83c80` → `0x82b9d0f0`. O valor que faz
`0x82e74ee0` despachar ao oponente teria de vir de uma alteração posterior
ou de outro produtor. Há também um ramo distinto em `0x82e74ee0` para
o descritor em `lutador+0x3ad0`. Nele, o par de condições
`lutador+0x6c38` e `lutador+0x6c60`, junto ao campo `+0x14` do
descritor, pode selecionar o oponente. Falta ligar o caminho efetivo de
`C07c12` a um desses ramos.

O cruzamento de `wdat+0x34` → `wdms+0xa` com as 221 rotas jogáveis cujo
erro de pose distingue A/B por pelo menos 2 cm concorda com esta regra em
221 de 221 casos. Classe 607 usa a trilha A para quem comanda. As demais
classes dessa amostra (`606` e `−1`) conservam a letra da posição inicial.
Foram aceitas variantes com múltiplas chaves `wdat` quando todas apontavam
para a mesma classe. A medição manual de `HB226` é compatível com a mesma
regra. Essas medições são evidência indireta sobre a seleção do executor.

O gerador agora lê as tabelas `wdat` e `wdms` e preenche `blue` em 191
comandos de chão, 181 deles jogáveis. Aplica a classe 606 a transições
`T/U` e saídas `E`, e a classe 607 a entradas `S`. As 64 entradas fora
dessa cobertura seguem a seleção por pose, incluindo posições simétricas
e classes sem interpretação. O medidor verifica o encaixe da trilha
declarada e ainda mede a trilha e o lado de destino. O arquivo de rotas
do runtime ficou idêntico após regenerar as 255 rotas.

## Idles dos laços e espelhamento

`HA000_01` e `HR000_01` têm folhas A/B. `HB000` e `HW000` têm `_00` e `_02`,
sem `_01` no inventário local. Para `HA222_01`, `HA223_01` e `HR221_01`, o
RMS angular das primeiras chaves locais dos ossos animados, sem o root, é
igual entre os idles `_00` e `_01` na precisão de 0,1°. Nenhum dos três
encaixa por esse critério (30–42° no início). O sufixo `_01` sozinho é
insuficiente para escolher um idle de entrada. A avaliação de emenda precisa
comparar fases ao longo da janela, posições no rig e ambos os papéis. A
pré-geração de espelhos permanece pendente.

## Recortes preservados

| Recorte | Funções gravadas | Evidência REA `decompile_all` |
|---|---:|---|
| `standing_role_probe` | 38 | `ev_2020b69c6830cef1d44483e1460a51f792b02b7276b2452bbbe122f05d02fdd3` |
| `standing_lookup_probe` | 37 | `ev_24e158824be5bc3e2f1f9108bf90a95d2ae84bf1181cce1bb428b1726474c16f` |
| `standing_ls_probe` | 44 | `ev_1a6cc9daea88ee3621a69dfa87cd5ffefc2ed7a9147b665bf38da73c2878f0b3` |
| `standing_motion_probe` | 27 | `ev_8c17c070fa2de4d4c1efa1992786f08501405cd5d36c4ac33c057cb053dab868` |
| `navigation_controller_probe` | 21 | `ev_b0f7a578cf1c08ee3267153fdf09db055ad8e5c55de1e64d7a85916723d6ddeb` |
| `navigation_runtime_probe` | 26 | `ev_e91a0580063c03c2beb612374b36d5cb58908f504b7af83fc2ac71c65d50c922` |
| `navigation_yanm_probe` | 39 | `ev_deeff4ee1fb0f4c8e5b98dfc4212a7300d78bc3321811d4d7130b0c128fd887c` |
| `navigation_key_formats_probe` | 51 | `ev_7b6846282269b1a0fe6e0ff0a3aad18fee3c612ae4567eeaa48925a3bd1f0694` |
| `navigation_blend_probe` | 42 | `ev_31b2c2f972bfba5e8a9d60c998b1d9dbf1d658e75ee03b29626d1c8f27a848ab` |
| `navigation_speed_probe` | 21 | `ev_1a1e52b7abe0452e8769553ca1546a8ac736e78d6394e58972146bf87eb0a1d6` |
| `action_executor_probe` | 37 | `ev_3229908ecb846640b7958aea015de1174ad1c14f899aac89a7d9040e0cf7e130` |
| `pending_action_owner_probe` | 30 | `ev_6090dc6b508dc837b26c8b4df436e36d61de66760cf8302fd1aaa79668087c16` |
| `ground_partner_action_probe` | 37 | `ev_b1c356d4b285a8e711b974eb222f94ce4c680017a2fb586c16eb1e24af9b76a3` |
| `ground_action_dispatch_probe` | 24 | `ev_d860b9d21f083e5501e265e5e4851801102072d6fd2278b082bde20a9fe7b672` |
| `navigation_motion_weights_probe` | 38 | `ev_38e3b1418755568a0f15854281a78c603de149197ac9ca37253376735bec93bb` |
| `navigation_motion_apply_probe` | 36 | `ev_ac93f304e85b75f5a91d1895c93edf953f5513ebb1c012cff76a8a3bd0210baf` |
| `navigation_pose_mix_probe` | 32 | `ev_8a95fafafce8cbb7359e35bf46545d1e4e7b0dc42302465facc0d4bdb70393b4` |
| `ground_track_context_probe` | 27 | `ev_6bca0804fe6a2684cc7c9fc2cb5bbe69c7ff953203fd636747e41f2840e37fd7` |
| `navigation_blend_consumer_probe` | 20 | `ev_f8e5e487ee20cc9d53a3461ea6cd94d6ec7ea13957a2d0205d8b1c15370fa27c` |
| `navigation_mix_slots_probe` | 36 | `ev_2086eeeb2034df199e2dd4a7184585ffa3d5dd2d9e42e29ef187c258df399f30` |
| `ground_pending_writers_probe` | 27 | `ev_6bf295f77a8c1d363d9f5a2baefedcdbef4cca4bd902c6872c5a70c3d7fb3240` |
| `navigation_mix_caller_probe` | 34 | `ev_a8955f9d575bf733ff6f76105ba31f0fbf908e58b6a89c7361eec2da8ab16738` |
| `navigation_root_player_probe` | 30 | `ev_9d5f9dd71e6f8b26b5e85dbd44d97e502a50dbcb52a4cf5c39f515d14dd19692` |
| `ground_waza_descriptor_probe` | 30 | `ev_ed413a6f15632365a43f6ef063ec383ae006b7d2b3ba5de1da66e5f6e3f65477` |
| `navigation_player_transform_probe` | 25 | `ev_aeb2a92cbad2bbc140828080b7b05ae5fdf4f51cbd3cdd369be1444294ffabbd` |
| `navigation_root_commit_probe` | 29 | `ev_19994d1ca1c634c1f496ffdb47dae8f7d2cbacc797df0d47a2142244f03ccccf` |

As capturas do processo fecharam com código 0. O REA verificou o grupo que
iniciou e removeu a raiz temporária. O recorte `standing_motion_probe`
registrou um PID cujo ambiente o processo não pôde ler.
