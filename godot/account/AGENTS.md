# Conta e Face Scan

O jogador escaneia o rosto pelo celular e aplica em MY FIGHTER. **Siga o plano v4 do operador como
escrito**: o EOS é obrigatório, e o jogo roda só em computador (sem TV). Se um desvio parecer
melhor, meça e deixe o operador decidir.

## Partes

| Parte | Onde |
| --- | --- |
| Jogo | esta pasta: `AccountClient`, `FaceDownload`, `FaceCache`, `FaceManifest`, `FaceRestore`, `SecretVault` |
| Página, API e limpeza (Go, TypeScript, SQL do Supabase) | `web/`, repositório privado `open-mat-web` |
| Processador (Python, com textura em Rust) | `processor/`, repositório privado `open-mat-processor` |

O git do jogo ignora `web/` e `processor/`; `tools/services.sh` clona ou atualiza as duas. Mudança num
serviço se commita e envia de dentro da pasta dele. Push na `main` de cada um testa e publica no
Railway; cada um tem README e `NOTICE.md` próprios.

## No jogo

- Conta e Face Scan só aparecem com um servidor: `godot/account_server.cfg` (fora do git),
  `OPENMAT_SERVER` ou `options.cfg`. Em headless ficam desligados.
- Entradas: primeira tela (`WelcomePanel`), OPTIONS → Account e MY FIGHTER → FACE SCAN.
- A aparência só muda em **Aplicar**: o scan entra sobre o homem médio, os ajustes de rosto voltam
  ao meio e os do corpo ficam. Sair da conta apaga os arquivos; `FaceRestore` baixa de novo.
- De todo scan o jogo usa só a proporção da cabeça, no tamanho normal (`FaceManifest.weights_of`):
  foto não diz o tamanho de uma cabeça.
- `ScanProgress` mostra as etapas; o foco fica em VOLTAR para um ✕ sem querer não cancelar.
- As páginas seguem as cores do plano (azul na ação, vermelho em cancelar); as telas do jogo seguem
  o `DESIGN.md`.

## Produção

- Railway, projeto `openmat` na conta pessoal: `openmat-web`, `openmat-cleanup` (cron) e
  `openmat-processor`; Supabase em `sa-east-1`. Endereço:
  `https://openmat-web-production.up.railway.app`. Segredos em `~/.openmat.env`.
- **O trial do Railway acaba** em 30 dias ou US$ 5 a partir de 14/12/2026, e aí todos os serviços
  param. O plano limita cada serviço a 1 GB: por isso as fotos são cortadas no rosto antes de pintar
  e cada scan roda num processo próprio.
- A mesma API entrega as atualizações do jogo (`tools/AGENTS.md`).

## Malha e ajuste

- `FaceMesh.version()` muda com a cabeça, e o scan de outra versão é recusado. Mudou a cabeça: rode
  `tools/export_processor_head.sh` (escreve `processor/head/`) antes de publicar o processador.
- `eos_fit.py` dá pose e pontos por foto; `face_core.py` resolve sliders e poses juntos, com a lente
  livre; o residual de até 3 mm só fica se melhora as duas vistas reservadas.
- Python 3.12, porque o `eos-py` não tem pacote para versões novas. O modelo do EOS vem por
  `fetch_models.py` e é só para uso não comercial.
- **Precisão medida só em render sintético:** cerca de 1,9 mm, contra 2,4 mm da cabeça neutra. O
  limite é o detector de pontos. Em foto real não foi medida; um scan real do operador percorreu o
  fluxo inteiro em 15/12/2026.

## Testar num computador só

`tools/setup_mac.sh` prepara tudo num Mac e sobe `openmat demo`, com banco e Supabase em memória
(código de e-mail 123456). O celular usa o endereço HTTPS; o jogo,
`OPENMAT_SERVER=http://127.0.0.1:8765`, porque o Godot recusa o certificado próprio. `setup_mac.sh
stop` encerra. Com `OPENMAT_SERVER` em `~/.openmat.env`, o script só grava o endereço publicado.
