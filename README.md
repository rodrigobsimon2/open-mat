# Open Mat

> **PROJETO PESSOAL, EDUCACIONAL E SEM FINS LUCRATIVOS.** O Open Mat não é
> vendido nem monetizado de nenhuma forma e não tem relação com o UFC, a THQ,
> a EA, a IBJJF, o ADCC ou qualquer organização citada no jogo.

Jogo de jiu-jitsu sem kimono (submission grappling) em Godot 4.7.2, feito
sobre as animações, os dados e as regras recuperados do UFC Undisputed 3
(Xbox 360) por engenharia reversa. O repositório é privado porque contém
assets extraídos do jogo original e o scan de rosto do operador.

As regras do projeto, as decisões do operador e o mapa do código estão em
[`AGENTS.md`](AGENTS.md). O sistema visual das telas está em
[`DESIGN.md`](DESIGN.md).

## Baixar e jogar

Cada build fica nas releases do repositório. A release `latest` tem a build
mais recente da `main`. A página de download fica em
<https://rodrigobsimon2.github.io/open-mat-site/>. Ela é pública, mas os
arquivos só baixam com login no GitHub e acesso a este repositório. O código da
página está em `site/`, e `tools/publish_site.sh` copia só a página para o
repositório público `open-mat-site`.

| Plataforma | Arquivo | Como abrir |
| --- | --- | --- |
| macOS (Apple Silicon) | `OpenMat-macos.zip` | Descompacte e abra `Open Mat.app`. |
| Windows (x86_64) | `OpenMat-windows.zip` | Extraia e rode `OpenMat.exe`. O `OpenMat.pck` fica na mesma pasta. |

```sh
gh release download latest -R rodrigobsimon2/open-mat -p 'OpenMat-macos.zip'
gh release download latest -R rodrigobsimon2/open-mat -p 'OpenMat-windows.zip'
```

O app do Mac tem assinatura ad-hoc, sem notarização. Baixado pelo
navegador, o macOS bloqueia a primeira abertura. Para liberar, vá em Ajustes
do Sistema → Privacidade e Segurança → Abrir Mesmo Assim. Baixado pelo `gh`,
abre direto.

O jogo se controla só pelo DualSense. A build já aponta para o servidor
publicado do Face Scan (MY FIGHTER → APARÊNCIA FÍSICA → FACE SCAN). A trilha
sonora não vai na build, porque fica fora do git.

## Gerar uma build

O workflow [`release.yml`](.github/workflows/release.yml) exporta as duas
plataformas num Linux do GitHub e publica a release.

A versão do jogo é o `config/version` de
[`godot/project.godot`](godot/project.godot), três números como `0.1.0`. O
número da rodada do workflow vira a build. A versão e a build entram no app do
Mac, nas propriedades do `.exe` e no título da release ("Open Mat 0.1.0
(build 12)"). O jogo mostra a versão no menu principal, acima dos comandos. A
página de download (`site/`) também a mostra, e um teste falha se ela divergir
do `project.godot`.

```sh
gh workflow run release.yml   # troca a release "latest"
git tag v0.1.0 && git push origin v0.1.0   # release permanente; a tag precisa bater com config/version
```

Para lançar uma versão nova, mude o `config/version` e os dois números de
`site/index.html`, faça o commit e crie a tag.

A exportação é o script [`tools/export_game.sh`](tools/export_game.sh), que
também roda em qualquer Linux x86_64. O script altera a pasta que recebe,
então passe uma cópia de `godot/`:

```sh
rsync -a godot/ /tmp/om/godot/
tools/export_game.sh /tmp/om/godot build https://openmat-web-production.up.railway.app
```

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
| `web/`, `processor/`, `supabase/`, `native/` | Serviço do Face Scan. |
