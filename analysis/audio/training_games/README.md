# Sons dos minijogos de treino do original (`UFC_TRAINING_GAMES`)

Pedido do operador em 17/12/2026: "faça um REA e busque pelos sons do treino no jogo
original". Análise estática; nada foi capturado com o jogo rodando.

## Observação

- O banco Wwise `UFC_TRAINING_GAMES` é `extracted/sound/english(us)/1682035596.bnk`
  (id `0x6441d38c`, FNV-1 do nome em minúsculas; nome lido em
  `analysis/audio/wwiser/banks.xml`). Tem 19 eventos e 52 mídias embutidas
  (`analysis/audio/wwise_events.json`).
- `FUN_82c6e7b8(índice)` (`analysis/decompiled/functions/0x82c6e7b8.c`) monta na pilha
  uma tabela de 34 ids de evento e toca o do índice (`FUN_827d68e0(..., id, 3)`). Os
  índices 9 a 25, menos o 18, são 16 dos 19 eventos do banco de treino. Os outros índices
  são de `UFC_AUDIO` e dos bancos de menu.
- Os outros três eventos do banco: `0x7b23deb2` e `0x6ce7bd33` estão na tabela de sons da
  luta (`0x82cf25b0`, já exportados por `tools/export_fight_audio.py`); `0x16841ee4` é
  montado em `0x82b3d3c0`, função não decompilada.
- Nenhum nome de evento do banco está no executável: das 35 mil cadeias da imagem, só
  `PLAY_ERROR`, `PLAY_TOGGLE`, `PLAY_POPUP`, `PLAY_SELECT` e `PLAY_SCROLL` batem com
  algum evento, e nenhum é do treino.

| Índice | Evento | Mídias (duração) | Quem chama com o índice fixo |
| --- | --- | --- | --- |
| 9 | `0x86061607` | 12875364 (1,24 s), 281362807 (2,98 s) | ninguém achado |
| 10 | `0x3f9ec594` | 721987145 (1,81 s); o evento também para outros sons | `0x82bd8f50`, `0x82bd9b00` |
| 11 | `0x53279ad0` | 170516404 (0,79 s) | ninguém achado |
| 12 | `0x29dc1054` | 673504400 (0,19 s) | ninguém achado |
| 13 | `0x7413c365` | 672160351 (0,60 s) | `0x82e02218`, `0x82e127c0` |
| 14 | `0xb672b18f` | 421318542 (1,45 s) | `0x82e04cb8`, `0x82e10fc8` (nota 3) |
| 15 | `0xa93e002b` | 445881799 (1,41 s) | `0x82e10fc8` (nota 2) |
| 16 | `0xd69bf923` | 445881799 (1,41 s), toca e para | `0x82e0c998`, `0x82e10fc8` (nota 1) |
| 17 | `0xcd7fc182` | 340282647 (0,62 s) | `0x82e12820` |
| 19 | `0x1995c20e` | 382655915 (0,44 s) | ninguém achado |
| 20 | `0x17b24955` | 991903920 (0,45 s) | ninguém achado |
| 21 | `0x014560a1` | 395501270 (0,61 s) | ninguém achado |
| 22 | `0x930f9c61` | 384048862 (1,24 s), 893099441 (1,20 s) | ninguém achado |
| 23 | `0xdb4ea215` | 882848036 (0,33 s) | ninguém achado |
| 24 | `0x39473ea2` | quatro de 0,05 a 0,07 s (sorteio) | ninguém achado |
| 25 | `0xa16275bc` | três de 0,09 a 0,28 s (sorteio) | ninguém achado |

O índice 18 (`0x5126c22a`, de `UFC_AUDIO`) é chamado por `0x82e04cb8`, `0x82e07518` e
`0x82e0c998`, as mesmas funções dos índices 14 e 16.

## Inferência

- As funções de `0x82e02218` a `0x82e12820` são dos minijogos de treino: guardam
  pontuação limitada a 0..1000, tempos e contadores, e só elas usam os índices 13 a 17.
- Índice 13: toca quando um intervalo vence e a pontuação cai (`0x82e02218`), e ao
  trocar de fase (`0x82e127c0`). Parece o aviso de perda ou de troca.
- Índice 16: toca quando um contador sobe (`0x82e0c998`). Parece a repetição contada.
- Índices 16, 15 e 14: `0x82e10fc8` escolhe um deles pela nota 1, 2 ou 3 de uma etapa.
- Índice 17: toca ao começar uma contagem de 60,0 (`0x82e12820`). Parece o início.
- Índice 18 (fora do banco): toca quando a etapa termina mal ou acaba.

## Lacuna

- Qual minijogo cada função atende não foi identificado, nem o que se ouve em cada
  evento: os arquivos foram decodificados, não ouvidos.
- Os índices sem chamada fixa chegam por índice variável (`0x8296eeb0`, `0x82c6e988`,
  `0x82d1dd50`) ou por código não decompilado.
- Por isso nenhum destes sons foi ligado nas academias do Open Mat.

## Para ouvir

```sh
python3 tools/wwise_hirc.py extracted/sound --out analysis/audio/wwise_events.json
~/tools/_dl/vgmstream/bin/vgmstream-cli -o saida.wav "extracted/sound/english(us)/<mídia>.wem"
```
