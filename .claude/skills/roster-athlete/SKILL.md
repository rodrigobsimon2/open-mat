---
name: roster-athlete
description: Incluir, substituir ou retirar atletas no Open Mat, reconstruir rostos de fotos neutras com MICA, FLAME e FreeUV e diagnosticar o encaixe do rosto, cabelo, pescoço ou gola no roster. Para arte de roupa use kit-adaptation.
---

# Alterar um atleta do Open Mat

Leia `tools/roster_scrape/AGENTS.md`, `godot/humans/AGENTS.md` e a seção de roster de
`godot/career/AGENTS.md`. Trabalhe pelo ID. Exemplo de busca na raiz do projeto

```sh
rg 'light_13|Ethan Crelinsten' godot/assets/career/roster.json tools/roster_scrape
```

## Troca de atleta

- Compare ID, nome, foto, academia, peso e homônimos antes de escolher a tabela de origem no guia.
  Confira se o ID é usado por campeões ou exceções de carreira. Preserve a semente de estilo.
- Gere o JSON pelo comando do guia. Compare IDs, divisões, notas e `look` antes e depois.
  Uma substituição ganha ID novo. Verifique que o save antigo não transfere o cartel.
- Fotos e intermediários ficam no cache. Revise o diff dos arquivos gerados por ID e os créditos.

## Uma foto nova

Use a neutra do ID como referência para a folha e para o molde. Siga a seção Rostos do guia.
Isole o lote solicitado em uma pasta de entrada. Quando usar GPU no Modal, encerre o trabalho
também em caso de erro e confira que não ficou um contêiner do lote rodando.
Compare o trio de saída .bin, .webp e _eye.webp com o ID em look.residual.
Confira cabelo e cor no face_overrides.tsv. Preserve a pele suave e a barba da foto.
O fluxo antigo de sliders serve para quem ainda não tem pele de foto.

## Pescoço e roupa

Reproduza com o peso e nome reais em RivalBody.of. Compare a mesma malha com e sem o residual,
mantendo os morphs. RosterFace.fitted limita a correção do molde pela influência de Bip Head.
Verifique os dois comprimentos de manga e os olhos. Se o defeito também aparece sem a foto,
inspecione HumanAssembler e a roupa da base antes de mudar a máscara. Para estampas use kit-adaptation.

```sh
./tools/godot_test run_human_tests
./tools/godot_test run_bracket_tests
./tools/godot_test run_caf_tests
```

O teste de gola mede a pose de referência. Siga o guia da raiz para autorização de imagem 3D.
Informe separadamente o que foi medido e o que foi visto durante a luta.
