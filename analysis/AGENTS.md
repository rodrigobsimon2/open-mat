# Engenharia reversa

Preserve tudo aqui: são evidências. Não edite arquivo gerado, e reutilize um recorte antes de abrir
sonda nova.

## Alvo

UFC Undisputed 3 (Xbox 360). ISO SHA-256
`227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd`; `default.xex` SHA-256
`39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`. Identidade em
`analysis/evidence/`.

## Ferramentas

- REA com Ghidra 12.1.3 (JDK 21), linguagem `PowerPC:BE:64:Xenon` (extensão GhidraXenon na instalação
  principal em `~/tools/ghidra_12.1.3_PUBLIC`; o REA só aceita linguagem instalada ali).
- O REA não abre XEX: `python3 tools/xex_image.py extracted/default.xex` gera a imagem de memória
  (base `0x82000000`, entrada `0x823c7e68`).
- Em `capture_process_scenario` use `idle_timeout_ms` perto de `timeout_ms`: o padrão de 30 s mata
  execução silenciosa e deixa Java órfão.
- `tools/xenon_probe` (Rust) separa uma lista de funções numa sonda pequena, com o `run.sh` da
  decompilação: `xenon_probe <nome> <0xendereço>…`.
- Recortes em `analysis/motion_assets/<nome>_probe/`; decompilação geral em `analysis/decompiled/`
  (fora do git).

## Formatos

Unidades do original: centímetros, Y negativo para cima.

| Formato | Leitor em `tools/` |
| --- | --- |
| `.pac`, `.mpc` | `mpc_catalog.py`, `motion_mpc.py` |
| `JBOY`/`YOBJ`, malhas | `jboy_to_glb.py` |
| `YANM`/`YATR`, animações | `yanm_decoder.py`, `yanm_chunks.py` |
| `YCX`, colisão | `ycx_reader.py` |
| `pms/pb`, cenas com câmera (30 quadros por segundo; o canal `0x0100` guarda passos) | `pms_scene` (Rust) |
| Texturas | `lzx_texture.py`, `ytx_reader.py` |
| Wwise | `wwise_pck.py`, `wwise_hirc.py` |
| Narração: que fala é de que situação, falas em wav e em mp3 com capítulos | `ufc_commentary` (Rust) |
| `sys/wtbp`, `wdat`, técnicas | `wdat_table.py`, `grappling_catalog.py` |
| `wazatbl`, comandos | `waza_table.py`, `original_commands.py` |
| Árvores da CPU (`ai.pac`) | `ai_tree.py` |

Outras tabelas: `posMv` (motion e posição), `sys/alist`, `sys/acno`, `sys/tmlist`, `sys/ragd`
(ragdoll Havok 2010.1), `sys/prtb` (estamina e finalização), `sys/pcam_v3` (câmeras).

## Endereços úteis

Despacho de comando `0x82e74ee0`; buffer de entrada `0x82e97840`; espelhamento `0x82e98138`; por
quadro do lutador `0x82ca64b0` (clipe → IK → ragdoll `0x82bf1100` → `0x82648fe8` → cópia
`0x82bec6e0`); chave global do ragdoll `0x8333a0dc`; tabela de corpos `0x83333f18`;
escolha das cenas do pós-luta `0x822c4bf0` (`motion_assets/cutscene_flow_probe/README.md`).

## Original rodando

**Quem joga é o operador; eu só leio memória.** Nada de controle virtual, foco de janela ou clique.

- Xenia Canary em `C:\Users\rodrigosimon\xenia-canary` e a recompilação nativa `UFC3ReX`
  (`ufc3.exe`). Memória do jogo = endereço do hóspede + `0x100000000`. Corpos `hkpRigidBody` pelo
  nome em `+120`; rotação `+0xf0`, posição `+0x120`, inércia `+0x1a0`.
- **Captura:** `tools/ufc_reader` (Rust, alvo `x86_64-pc-windows-gnu`, compilado no WSL):
  `ufc_reader.exe stream "$(wslpath -w <pasta>)" <segundos> [--hz 30]` numa luta ou no free practice.
  Grava `layout.json` e `frames.bin`; `<pasta>/stop` encerra.
- **Qual clipe tocou:** `python3 -m tools.clip_library` decodifica os clipes uma vez; `cargo run
  --release --manifest-path tools/clip_match/Cargo.toml -- <captura> analysis/cache/clip_library
  <saída>.tsv` compara cada quadro com todos.
- A pausa do free practice tem Action List, Position Table e Position Change. As 36 posições estão em
  `analysis/original_action_list/positions.json`.

## Outros jogos lidos

| Jogo | O que saiu | Guia |
| --- | --- | --- |
| EA Sports UFC, celular, 2014 | O chão, por `tools/ant_bank` | `ufc_mobile_1/README.md` |
| EA Sports UFC Mobile 2 | Só a forma das regras; nada no jogo | `ufc_mobile_2/README.md` |
| NBA 2K HQ | A forma do builder; nenhum número | `nba2k_hq/README.md` |

`graphics_gap/README.md` compara a imagem do original com a nossa em 06/12/2026, ainda no
renderizador Mobile: vale pelo que descreve do original.
