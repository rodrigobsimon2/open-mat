# sys/prtb: parâmetros de jogo e onde vão parar (30/11/2026)

- `decode_prtb.py <out>`: lê `extracted/mpc_catalogs/static_x/root/sys/prtb`
  (chaves `{char[4], u16 início, u16 contagem}` a partir de 0x860; valores em
  `0x860 + 4·índice`) → `prtb_values.json` (300 chaves).
- `param_index.json`: tabela do XEX em `0x8333bd00` (0x477 entradas
  `{ponteiro da chave, subíndice}`) → `[índice, chave, sub, valor]`.
- `map_loader_globals.py <param_index> <out>`: lê o carregador `0x82edc01c`
  (lfs X(r10) → stfs Y(r9), r9 = 0x8333a0b0) → `loader_0x82edc01c_globals.json`
  (global → chave/valor). O ramo `X0xx` roda quando o byte de modo em
  0x83542927 vale 1; o ramo padrão (`N4xx`) é o usado aqui.

Essas globais eram tidas como "zeradas, carregadas em execução" no minigame de
finalização; o carregador mostra que vêm daqui. Rodar da raiz do repositório.
