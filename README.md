<p align="center">
  <img src="godot/assets/presentation/open-mat-cover-logo.png" alt="Open Mat The Game" width="420">
</p>

# Open Mat

> **PROJETO PESSOAL, EDUCACIONAL E SEM FINS LUCRATIVOS.** O Open Mat não é
> vendido nem monetizado de nenhuma forma e não tem relação com o UFC, a THQ,
> a EA, a IBJJF, o ADCC ou qualquer organização citada no jogo.

Um jogo de jiu-jitsu com e sem kimono para Mac e Windows, feito em Godot
4.7.2 sobre as animações, os dados e as regras recuperados do UFC Undisputed 3
(Xbox 360) por engenharia reversa. Baixe em
<https://theopenmatgame.space/> ([English](https://theopenmatgame.space/en/)).

## O que tem no jogo

- **A luta.** Sem golpes e sem grade: queda, passagem, raspagem, pegada de
  costas e finalização, em 383 transições de posição do original. Os dois
  corpos são ragdolls simulados que colidem um com o outro, e a estamina pesa
  em tudo.
- **Quatro regras.** UFC BJJ (3 rounds de 5 minutos, três juízes), IBJJF
  (10 minutos, pontos e vantagens, com e sem kimono), UFC BJJ Opens (6 minutos, pontos positivos
  e negativos) e ADCC (Opens, Trials e Worlds), em cinco arenas.
- **A carreira.** Começa aos 21 anos numa academia, com calendário cheio,
  inscrição, energia e fadiga. As Mat Coins pagam notas, traits e kits, e as
  marcas pagam por missão cumprida.
- **O kimono.** A primeira metade da temporada da IBJJF é de kimono e a segunda
  sem ele. São três cores, faixa preta, pegadas de gola e manga, guardas como a
  aranha e a De La Riva, 153 técnicas e defesas próprias, como o
  estrangulamento de gola, o relógio e o arco e flecha, e nada de chave de
  calcanhar.
- **O lutador.** Corpo, rosto, 88 cortes de cabelo e 16 barbas, editados peça
  por peça. O Face Scan, opcional, põe o rosto do jogador no jogo a partir de
  fotos do celular.
- **Os treinos.** Uma academia de jiu-jitsu e uma de força, jogáveis entre os
  eventos, e 68 aulas no Learn to Play: 33 sem kimono e 35 com.

Você pode jogar com DualSense, controle de Xbox, celular, teclado e mouse
ou só com o teclado. Troque as teclas em OPÇÕES → TECLAS. O jogo está em
português e inglês.

## Usar o Android ou iPhone como controle

O jogo roda no Windows ou macOS. O celular funciona como controle pelo
navegador, sem instalar aplicativo.

1. Conecte o celular e o computador à mesma rede de confiança. A conexão
   local usa HTTP e WebSocket sem criptografia.
2. No jogo, abra **Opções → Controle pelo celular**. Se o computador tiver
   mais de uma rede, escolha a do celular em **Trocar rede**.
3. Leia o QR Code com a câmera. Abra o link no Chrome do Android ou no
   Safari do iPhone. Mantenha a página aberta e vire o celular na horizontal.
   Use **Tela cheia** se o navegador oferecer essa opção.
4. Teste os dois analógicos na tela de pareamento. No direcional, selecione
   **Voltar** e confirme com ✕. A conexão continua ativa durante a partida.

**Tela cheia no iPhone.** Mantenha o menu de pareamento aberto no computador.
No Safari, toque em Compartilhar → Adicionar à Tela de Início. Ative
[Abrir como App da Web](https://support.apple.com/pt-br/guide/iphone/iphea86e5236/ios)
se aparecer. Abra o ícone criado e digite o código de seis dígitos exibido
no jogo. Se o endereço do computador mudar, recrie o atalho pelo QR Code.

Use LS para andar, RS para as transições, R2 para defender e R3 para
finalizar. Para encerrar a sessão e invalidar o QR Code, volte ao mesmo
menu e escolha **Desconectar celular**.

## Perguntas rápidas

- **É de graça?** É. Não tem preço, anúncio nem doação.
- **Dá para jogar contra outra pessoa?** Não, as lutas são contra a CPU.
- **Tem lutadores de verdade?** Os rivais da carreira usam nomes e academias dos
  rankings públicos sem quimono. O país vem da ficha quando disponível. Alguns
  rostos são aproximações feitas no editor a partir de fotos do BJJ Heroes e do
  Nogipedia. As fotos ficam fora do jogo e do repositório. O jogo gera os
  demais rostos, os corpos, as notas e os resultados. Nenhum deles participa do projeto, e quem quiser sair
  da lista pode pedir. O seu lutador, os árbitros e os técnicos são inventados.
- **Por que o Mac e o Windows avisam antes de abrir?** O programa não tem
  assinatura paga. A página ensina a abrir e a conferir o SHA-256.
- **Roda em Linux?** Não há build pronta, só pelo código (abaixo).
- **Posso usar o código?** O repositório é aberto para leitura e estudo e não
  traz licença de uso. Veja o [`NOTICE.md`](NOTICE.md).

## Créditos

O Open Mat fica de pé sobre o trabalho de muita gente. A lista completa, com
as licenças, os avisos e o pedido de retirada, está no [`NOTICE.md`](NOTICE.md).

| O quê | De quem |
| --- | --- |
| Animações, câmeras, torcida, sons de luta e regras | UFC Undisputed 3, da Yuke's e da THQ |
| Motor e física | [Godot Engine](https://godotengine.org/) e Jolt |
| Sons dos menus | [Kenney Interface Sounds](https://kenney.nl/assets/interface-sounds) (CC0) e [Maaack’s UI Sound Controller](https://github.com/Maaack/Godot-UI-Sound-Controller) (MIT) |
| Corpo, roupas de rua e barbas | [MakeHuman](https://static.makehumancommunity.org/) e MPFB |
| Cortes de cabelo | QuadDubs (CAP Hairstyle Overhaul) e Lisocacci (Hidden Hairstyles) |
| Parte das animações de chão | EA Sports UFC para celular, da Electronic Arts |
| Técnicas de kimono | BeJJ, da Smash Mountain Studio |
| Animações extras | Mixamo (Adobe) e Universal Animation Library (Quaternius) |
| Modelos 3D de arenas, academias, objetos e do kimono | Tripo |
| Face Scan | [EOS](https://github.com/patrikhuber/eos) e Surrey Face Model (Patrik Huber, Universidade de Surrey), [MediaPipe](https://github.com/google-ai-edge/mediapipe) (Google) |
| Rostos do roster | [MICA](https://github.com/Zielon/MICA) (Wojciech Zielonka, Timo Bolkart e Justus Thies) e [FLAME](https://flame.is.tue.mpg.de/), do Instituto Max Planck de Sistemas Inteligentes, com agradecimento; MediaPipe (Google) e CLIP (OpenAI) |
| Bandeiras e fontes | Panayiotis Lipiridis; Barlow (Jeremy Tribby) e Inter (Rasmus Andersson) |
| Ferramentas | Ghidra, Xenia Canary, Blender, Debug Drawer, RunSheet, Camera Composition Tools |
| Trilha sonora | Os artistas, gravadoras e editoras de cada faixa, citados no jogo |
| Código | [rodrigobsimon2](https://github.com/rodrigobsimon2), com o Claude Code, da Anthropic |

## O repositório

As regras do projeto e as decisões do operador estão em
[`AGENTS.md`](AGENTS.md), que indica o guia de cada pasta do código. O sistema visual das telas está em
[`DESIGN.md`](DESIGN.md). A página do projeto fica em
<https://theopenmatgame.space/>: o código dela está em `site/`, e
[`pages.yml`](.github/workflows/pages.yml) a publica a cada mudança na `main`.

As builds de macOS e Windows ficam na
[release `latest`](https://github.com/rodrigobsimon2/open-mat/releases/tag/latest), e
o jogo instalado se atualiza a partir dela. O Face Scan usa
dois serviços com repositórios próprios e privados, `open-mat-web` e
`open-mat-processor`, cada um com os testes e a publicação dele.

## Gerar uma build

O workflow [`release.yml`](.github/workflows/release.yml) exporta macOS e
Windows num Linux do GitHub e publica a release. Ele só roda à mão ou por uma
tag, e a release fica pública como o repositório.

A versão do jogo é o `config/version` de
[`godot/project.godot`](godot/project.godot), três números como `0.1.0`. O
número da rodada do workflow vira a build. Os dois entram no app do Mac, nas
propriedades do `.exe` e no título da release. O jogo e a página mostram a
versão, e um teste falha se a página divergir do `project.godot`.

```sh
gh workflow run release.yml   # troca a release "latest"
git tag v0.1.0 && git push origin v0.1.0   # release permanente; a tag precisa bater com config/version
```

A exportação é o script [`tools/export_game.sh`](tools/export_game.sh), que
também roda em qualquer Linux x86_64. O script altera a pasta que recebe,
então passe uma cópia de `godot/`:

```sh
rsync -a godot/ /tmp/om/godot/
tools/export_game.sh /tmp/om/godot build https://openmat-web-production.up.railway.app
```

O download do Mac no site é o `OpenMat-macos.dmg`, montado e aberto num Mac do
GitHub pela etapa `dmg` do workflow; o `OpenMat-macos.zip` continua na release
para o `gh`. O app do Mac tem assinatura ad-hoc, sem notarização. Baixado pelo navegador, o
macOS bloqueia a primeira abertura: Ajustes do Sistema → Privacidade e
Segurança → Abrir Mesmo Assim.

## Rodar pelo código

No Mac, o [`tools/setup_mac.sh`](tools/setup_mac.sh) clona ou atualiza o
repositório, usa ou baixa o Godot fixado, importa o projeto e prepara o Face
Scan:

```sh
gh repo clone rodrigobsimon2/open-mat ~/open-mat && ~/open-mat/tools/setup_mac.sh
PLAY=1 ~/open-mat/tools/setup_mac.sh   # atualiza e abre o jogo
```

Em qualquer sistema com o Godot 4.7.2:

```sh
godot --path godot --editor   # editor
godot --path godot            # jogo
```

## Testes

```sh
./tools/test         # só as suítes alcançadas pela mudança
./tools/test --all   # todas
```

## Pastas

| Pasta | Conteúdo |
| --- | --- |
| `godot/` | O jogo. |
| `tools/` | Exportadores, leitores de formato, scripts de build e de setup. |
| `tests/` | Testes Python das ferramentas. |
| `inputs/` | Fontes de arte (kits, modelos do Tripo, scans). |
| `analysis/` | Evidências da engenharia reversa do original. |
| `site/` | A página do projeto. |
| `web/`, `processor/` | Clones dos serviços do Face Scan, trazidos por `tools/services.sh` e ignorados pelo git. |
