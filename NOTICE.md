# Avisos e créditos

**O Open Mat é um projeto pessoal, educacional e sem fins lucrativos.** Não é
vendido nem monetizado de nenhuma forma e não tem
relação, apoio ou patrocínio de nenhuma organização, evento, atleta ou marca
citada no jogo.

*English: Open Mat is a personal, educational, non-profit project. It is not
affiliated with, endorsed by or sponsored by the UFC, THQ, Yuke's, EA, 2K, the
IBJJF, the ADCC or any other organization, event, athlete or brand shown.
Rights holders can ask for the removal of any material by opening an issue.*

## Sem licença de uso

Este repositório está aberto para leitura e estudo. Ele não traz licença de
código aberto: nada aqui autoriza copiar, redistribuir ou usar o material em
outro projeto. Cada componente de terceiros segue a própria licença, listada
abaixo.

## Material do jogo original

As animações, as câmeras, os modelos da torcida, os sons de luta e as tabelas
de regras foram recuperados do **UFC Undisputed 3** (Xbox 360, 2012) por
engenharia reversa, para estudo. Os direitos autorais continuam dos seus
titulares. A pasta `analysis/` guarda as anotações dessa pesquisa. A imagem do
disco não está no repositório.

Parte das animações de chão (passagens, saídas e finalizações em
`godot/assets/motion_extra/ufc1_ground.res`) veio do **EA Sports UFC** para
celular (2014), também por engenharia reversa e para estudo, convertida para o
esqueleto do jogo. Os direitos são da Electronic Arts e dos demais titulares. O
aplicativo e os arquivos dele não estão no repositório.

As técnicas à venda na STORE da carreira (`godot/assets/motion_extra/bejj.res`)
vieram do **BeJJ**, jogo de cartas de jiu-jitsu da Smash Mountain Studio, também
por engenharia reversa e para estudo, convertidas para o esqueleto do jogo. Os
direitos são do estúdio, que não participa do projeto. O aplicativo e os
arquivos dele não estão no repositório.

Dizer que o projeto é educacional não dá ao projeto direito sobre esse
material.

## Marcas, nomes e fotos

UFC, UFC BJJ, IBJJF, ADCC, FloGrappling, BJJ Fanatics, GracieMag, Jiu-Jitsu
Magazine, Push Press BJJ e os nomes e logotipos de academias,
patrocinadores e fabricantes de roupas são marcas dos seus donos. Elas
aparecem só para representar o esporte. Os kits
da STORE reproduzem o desenho de produtos dessas marcas, inclusive o da
colaboração da Albino & Preto com o Wu-Tang Clan, cujo nome e símbolo são dos
seus donos. Os tênis e óculos de pódio seguem a mesma regra. O lutador do jogador, os árbitros e os
técnicos são pessoas genéricas. Os rivais da carreira (`godot/assets/career/roster.json`) foram
montados a partir dos rankings públicos sem kimono da IBJJF e da FloGrappling e das fichas do BJJ Heroes e do Nogipedia:
levam o nome e, quando a ficha diz, o país do atleta, e a academia verdadeira, cujo nome pertence aos seus donos.
Os rostos são aproximações calculadas a partir de imagens neutras, geradas por IA com base em
fotos públicas dos atletas. As fotos pertencem aos respectivos titulares e, como as imagens neutras,
ficam fora do repositório e do jogo. São distribuídos os parâmetros do editor, a forma da cabeça e a
textura de pele e de olhos calculadas. Os corpos seguem o sorteio do jogo. Notas, estilos e resultados são simulações.
Nenhum atleta autorizou, participa ou endossa o projeto. Quem estiver na lista e quiser sair pode pedir a retirada. As fotos de fundo das telas
(`godot/assets/career/backgrounds/`, `godot/assets/presentation/venues/`) pertencem aos seus autores e às pessoas
retratadas. A capa e a logo (`inputs/cover/`) são as que o operador forneceu (logo em 17/12/2026, capa em 29/12/2026). As marcas na roupa do atleta da capa (Academia Gorila, Manto, Submeta) são dos seus donos.

## Componentes de terceiros

| Componente | Onde | Licença ou condição |
| --- | --- | --- |
| [Godot Engine](https://godotengine.org/license/) | motor | MIT |
| [Kenney Interface Sounds](https://kenney.nl/assets/interface-sounds), [versão WAV de Calinou](https://github.com/Calinou/kenney-interface-sounds), cinco efeitos adaptados | `godot/assets/audio/ui/` | [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) |
| [Maaack’s UI Sound Controller 1.7.1](https://github.com/Maaack/Godot-UI-Sound-Controller/tree/v1.7.1), Marek Belski | `godot/addons/maaacks_ui_sound_controller/` | [MIT](godot/addons/maaacks_ui_sound_controller/LICENSE.txt) |
| [MakeHuman](https://static.makehumancommunity.org/about/license.html), malha, roupas e biblioteca de barbas | `godot/assets/humans/` | CC0 |
| CAP Hairstyle Overhaul (QuadDubs), com os Hidden Hairstyles (Lisocacci), mods de NBA 2K25 | 60 cortes em `godot/assets/humans/strands/`, convertidos por `tools/strands/pack.py` | Publicado sem licença escrita. Os direitos são dos autores e, no que vier do jogo, da 2K |
| MPFB 2 | ferramenta, fora do repositório | GPL-3.0 |
| [Mixamo](https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html) (Adobe), clipes de caminhada, espera, entrevista, reações e exercícios de academia | `inputs/mixamo/`, `godot/assets/motion_extra/` | Uso gratuito dentro de projetos, sem redistribuir os arquivos soltos |
| Universal Animation Library (Quaternius) | `inputs/quaternius/` | CC0 |
| Tripo | arenas, academias, medalhas, pódio, mobília e os tênis e óculos de pódio (a partir de imagens dos produtos) | Modelos gerados na conta do projeto |
| Debug Drawer, RunSheet e Camera Composition Tools | `godot/addons/` | MIT, texto em cada pasta |
| Bandeiras (Panayiotis Lipiridis) | `godot/assets/hud/broadcast/flags/` | MIT |
| [gamepad-viewer](https://github.com/e7d/gamepad-viewer) (Michaël "e7d" Ferrand, © 2017-2020), desenhos dos controles, sem as marcas dos fabricantes | `godot/assets/ui/pad_demo/` | MIT |
| Barlow, Barlow Condensed e Inter | pastas `fonts/` | SIL OFL 1.1 |
| [EOS](https://github.com/patrikhuber/eos) e [MediaPipe](https://github.com/google-ai-edge/mediapipe) | processador do Face Scan | Apache-2.0 |
| [Surrey Face Model](https://github.com/patrikhuber/eos) | processador do Face Scan, fora do repositório | Só uso não comercial |
| [MICA](https://github.com/Zielon/MICA) (Wojciech Zielonka, Timo Bolkart e Justus Thies, Instituto Max Planck de Sistemas Inteligentes) e [FLAME](https://flame.is.tue.mpg.de/) | ferramentas fora do repositório; a forma do rosto dos atletas do roster em `godot/assets/career/faces/` e nos sliders do `roster.json` foi calculada com elas | Só pesquisa, educação e projetos artísticos não comerciais; o modelo e o programa não são redistribuídos aqui |
| [FreeUV](https://github.com/YangXingchao/FreeUV) (Xingchao Yang, Takafumi Taketomi, Yuki Endo e Yoshihiro Kanamori, CVPR 2025) | ferramenta fora do repositório; a textura de pele dos atletas em `godot/assets/career/faces/*.webp` foi calculada com ela e suavizada | CC BY-NC-SA 4.0: não comercial, e essas texturas seguem a mesma licença |
| [CLIP ViT-B/16](https://github.com/openai/CLIP) (OpenAI) e [InsightFace](https://github.com/deepinsight/insightface) | ferramentas do roster, fora do repositório | MIT (código); modelos do InsightFace só para pesquisa não comercial |
| [Wan 2.2](https://github.com/Wan-Video/Wan2.2) (Alibaba), com o acelerador [LightX2V](https://github.com/ModelTC/Wan2.2-Lightning), no [ComfyUI](https://github.com/comfyanonymous/ComfyUI) | ferramentas fora do repositório; as cenas de `site/trailer.mp4` são gravações e imagens do jogo, repintadas ou animadas com elas | Apache-2.0 (Wan e LightX2V); GPL-3.0 (ComfyUI) |
| [ACE-Step 1.5](https://github.com/ACE-Step/ACE-Step-1.5) | ferramenta fora do repositório; a música de `site/trailer.mp4` | MIT |

## Trilha sonora

As músicas em `godot/assets/music/tracks/` são gravações comerciais. Os direitos
são dos artistas, das gravadoras e das editoras, citados no nome de cada arquivo e
na tela do jogo. O projeto não tem licença sobre elas, e nada aqui autoriza usá-las
ou redistribuí-las. O titular que quiser a retirada pode abrir uma issue.

## Face Scan e dados pessoais

O Face Scan é opcional. As fotos do rosto só saem do celular depois da
autorização, ficam num armazenamento privado em São Paulo (Supabase), são
processadas num servidor nos Estados Unidos (Railway) e são apagadas em seguida,
no máximo em 24 horas. O rosto gerado fica na conta até ser apagado. Pelo
celular ou pelo jogo dá para excluir o rosto e a conta inteira. O e-mail é usado
só para entrar.

## Pedidos de retirada

Se você é titular de algum material e quer que ele saia, abra uma
[issue](https://github.com/rodrigobsimon2/open-mat/issues) com o endereço do
arquivo.
