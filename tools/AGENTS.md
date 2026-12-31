# Ferramentas, build, atualização e página

Ferramenta nova é em Rust. Os exportadores e leitores do original estão em `analysis/AGENTS.md`;
roster e rostos, em `tools/roster_scrape/AGENTS.md`; testes, no guia raiz.

## Versão e release

- A versão é o `config/version` do `godot/project.godot`, só três números (o export recusa sufixo).
  BETA aparece no menu e na página. A página tem de mostrar a mesma versão (teste em
  `test_export_game.py`).
- **Não rode o workflow sem pedido.** `gh workflow run release.yml` troca a release `latest`, que é
  pública e alimenta a atualização automática. Uma tag `v<config/version>` cria uma permanente.
- Etapas do `release.yml`: `build` (`tools/export_game.sh`), `dmg` (monta e abre a imagem num Mac do
  GitHub), `defender` (o Microsoft Defender lê tudo, com amostra EICAR) e `publish`.
- `export_game.sh <cópia de godot/> <saída> <endereço do Face Scan>` **altera a pasta que recebe**:
  passe uma cópia. Precisa de cerca de 2 GB livres em `/tmp`, caminho fixo no Godot.
- O script liga `import_etc2_astc` só na cópia, tira o Debug Drawer (`drop_diagnostics`), corrige o
  checksum do `.exe` (`pe_checksum.py`) e roda o pacote do Windows em headless antes de zipar.
- **Arquivo lido como bytes** (SVG, trilha, página do celular, rostos) não vai no export sozinho:
  entra em `RawFiles.FOLDERS`, e o `check_raw_files` confere cada um dentro do `.pck`.
- O app do Mac tem assinatura ad-hoc e o do Windows nenhuma; os dois avisam na primeira abertura. O
  site baixa o `.dmg`, porque o zip chegava quebrado pelo navegador. A release leva
  `SHA256SUMS.txt`.
- A trilha sonora são gravações comerciais sem licença, no git e no executável por decisão do
  operador.
- Ícones: `tools/build_app_icon.py`.

## Atualização automática (`godot/updates/`)

- O jogo pergunta ao servidor do Face Scan (`GET /updates/{macos|windows}`), com a chave que o export
  grava em `account_server.cfg`. O `Updater` baixa só os trechos que mudaram, confere o SHA-256 e
  guarda em `user://updates/`; `UpdateToast` oferece reiniciar.
- `UpdateBoot` é o primeiro autoload e carrega o pacote antes de qualquer script: **não pode citar
  nenhum outro**. Build que não chega ao menu em duas aberturas é descartada, o jogo volta à versão
  **instalada** (não à última baixada), e o aviso manda baixar pela página. Versão nova do Godot
  exige download completo.
- **Nunca `--main-pack`:** o executável oficial do Godot 4.7 aborta com ele, embora o do editor
  aceite. O que o motor leu antes (autoloads, input, ajustes, barramentos) o `UpdateSettings` refaz
  a partir do pacote novo.
- **`project.godot` e `update_boot.gd` congelados** enquanto alguém jogar da 1.0.12 à 1.0.15: essas
  versões ainda pedem a reabertura quando um dos dois muda, e perdem a atualização. Autoload novo
  nasce de um antigo (`GamePreferences`), ação nova nasce em código, e `run_update_tests` cobra.
- Quem instalou até a 1.0.11 não recebe nada da 1.0.12 em diante pela mesma causa, e precisa baixar
  o jogo uma vez. O save fica em `user://` e continua.
- No Mac quem reabre é o `open -n` do sistema (`UpdateBoot.reopen`).
- Conferido com o executável oficial de Windows num projeto mínimo; no Mac, sem registro.

## Mac do operador

`tools/setup_mac.sh` clona ou atualiza, usa ou baixa o Godot fixado, importa e abre o editor (`PLAY=1`
abre o jogo). Ele também prepara o Face Scan (`godot/account/AGENTS.md`).

## Página (`site/`)

- HTML estático em português e em `site/en/`, com o mesmo CSS e o sistema do `DESIGN.md`: **toda
  mudança de texto entra nas duas**. Sem capturas do jogo: as imagens são a logo e o
  trailer. `pages.yml` publica a pasta inteira a cada mudança na `main`, então nada interno mora ali.
- `site/trailer.mp4` é um arquivo só para as duas línguas, abaixo de 30 MB, e só baixa no clique. As cenas
  são gravações e imagens do jogo refeitas por IA, e a página diz isso; ninguém do roster aparece. A montagem
  fica fora do repositório, em `~/tools/modal/trailer/scripts/monta.sh`. A capa (`trailer.jpg`) não
  destaca marca de evento.
- Os números da página e do README (transições, aulas, cortes, arenas) acompanham o jogo.
- `https://theopenmatgame.space/` é domínio do operador na Hostinger, com os quatro registros A do
  GitHub Pages em `@` e em `www`. O mesmo domínio envia os códigos de login pelo Resend: **não apague**
  `resend._domainkey`, `send`, `rsend` e `_dmarc`.
- No JSON-LD não vai número de versão, porque o teste lê todo `x.y.z` da página. Pelo mesmo motivo as
  marcas da Apple e do Windows são máscaras em arquivo.
