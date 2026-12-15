# Open Mat

> **PROJETO PESSOAL, EDUCACIONAL E SEM FINS LUCRATIVOS.** O Open Mat não é
> vendido nem monetizado de nenhuma forma e não tem relação com o UFC, a THQ,
> a EA, a IBJJF, o ADCC ou qualquer organização citada no jogo.

Jogo de jiu-jitsu sem kimono (submission grappling) em Godot 4.7.2, feito
sobre as animações, os dados e as regras recuperados do UFC Undisputed 3
(Xbox 360) por engenharia reversa. Os direitos sobre esse material e sobre as
marcas são dos seus titulares. Os avisos, os créditos e o pedido de retirada
estão em [`NOTICE.md`](NOTICE.md). O repositório está aberto para leitura e não
traz licença de uso.

As regras do projeto, as decisões do operador e o mapa do código estão em
[`AGENTS.md`](AGENTS.md). O sistema visual das telas está em
[`DESIGN.md`](DESIGN.md). A página do projeto fica em
<https://rodrigobsimon2.github.io/open-mat/>: o código dela está em `site/`, e
[`pages.yml`](.github/workflows/pages.yml) a publica a cada mudança na `main`.

O jogo se controla só pelo DualSense. As builds de macOS e Windows ficam na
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

O app do Mac tem assinatura ad-hoc, sem notarização. Baixado pelo navegador, o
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
