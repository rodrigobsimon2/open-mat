# EA Sports UFC Mobile 2 (1.11.09): o que o APK diz da luta agarrada

Pedido do operador (26/12/2026): "rode um REA nesse APK". Daqui só sai a **forma das
regras**. Nenhum número, nome, texto ou asset da EA entra no jogo; os arquivos extraídos
ficam em `analysis/cache/ufc_mobile_2/` (fora do git).

## Alvo

- `ufc-mobile-2-1-11-09.apk`, 98.846.075 bytes, SHA-256
  `f6cfe187cd8c005d335a735a214a24ba557219d37fd55e9023890b67ba50b015`, pacote
  `com.ea.gp.easportsufc2`. Assinaturas v1, v2 e v3 declaram o mesmo certificado (lido, não
  verificado criptograficamente; evidência REA `ev_e96a5a12…`).
- O jogo está em `lib/arm64-v8a/libUFCMobileNeon.so`, SHA-256
  `756db4feec0c7c79a565ad5404d81eb0fe3340704403a3569216b753d28c9a90` (ELF arm64, 78 MB, sem
  símbolos, 175.424 funções em `.eh_frame_hdr`). Os endereços abaixo são os do arquivo.
- A interface e a carreira são Haxe compilado para C++ (classes `com::ea::ufc`, `madden::ui`).
  A luta é o motor de animação da EA: 797 classes de asset que descrevem os próprios campos.

## Como foi lido

Não abri a biblioteca inteira no Ghidra (52 MB de código, máquina de 8 GB). `carve.py` monta um ELF só
com as janelas `0x2d50000-0x2dc0000`, `0x2f20000-0x2f30000` e `0x30c0000-0x30c8000`, nos
endereços originais, com as relocações aplicadas (SHA-256 `10d9539e…`), aberto pelo REA com
Ghidra 12.1.3. `xref.py` acha as funções que usam um texto. `schema.py` lê as classes
registradas por `0x2ccd390` e os campos de `0x2cdce88`: 797 classes e 3.981 campos em
`schema.json`; em 126 classes a contagem de campos não bate com a declarada. Os três
scripts e o JSON estão no cache.

## Observado

### Disputa de finalização (`UFCSubmissionGameSceneOp`, `0x2d78ba4`)

Os nomes das entradas não estão no binário (chegam por posição, `0x2d797e8`). Os códigos de
direção batem com `submission_gate_up/down/left/right` (1 a 4) e `*_blocked` (5 a 8).

| Regra | O que faz |
| --- | --- |
| Quatro portões | Cima, baixo, esquerda e direita, cada um de +1 a −1. O ângulo do analógico escolhe o quadrante. A força da inclinação não conta: basta ser maior que zero. |
| Quem empurra | Um lutador por vez. Segurar uma direção leva aquele portão a −1 em um tempo `T` constante. O portão largado guarda o progresso. |
| Bloqueio | Se o outro aponta para o mesmo lado, o portão não anda. Um booleano de entrada liga ou desliga isso. |
| Trocar de lado | Só depois de uma espera desde a última troca. |
| Fechar um portão | O contador de quem empurra sobe 1, e os quatro voltam a +1. |
| Contra-ataque | De tempos em tempos quem não empurra recebe uma direção sorteada. Acertar dentro da janela `W` soma `i` ao contador dele se a resposta vier em até `W / i` (de `N` até 1), e os portões voltam a +1. Deixar passar não custa nada. |
| Errar o contra-ataque | Os quatro portões andam juntos a favor de quem empurra. |
| Atraso | Uma resposta à direção anterior ainda vale dentro de uma tolerância. |

### IA da finalização (`AiSubmissionAsset`, `0x2d93e08`; leitor em `0x2dac8f8`)

- Cada finalização tem portões, estilos, estágio, quem começou, papel, intensidade e direção do
  empurrão, custo em tempo para fechar o portão e custo de estamina por segundo. Padrões:
  progresso de −1 a 1 e interesse mínimo de 0,3 (`0x2dac884`).
- Nomes dos fatores por portão: proximidade de fechar, movimento, custo de tempo e de estamina
  para mim e para o outro. Fatores gerais: a minha estamina, a do outro e o estágio.
- O estilo do lutador troca o conjunto de curvas (`AiSubmissionStyleTuningAsset`).

### Plano e tendências (`PlanGoalAsset`, `0x2f22ebc`)

Um objetivo tem peso, ação, resultado, estado de plano, duração máxima, itens, pré-condições e
**um desejo por tendência**. São 12 tendências com nome, entre elas lutador de jiu-jitsu, xadrezista,
finalizador adaptativo, dominância, desgaste e "de costas no chão".

### Vocabulário de grappling

- 12 posições de chão (guarda, meia, montada, costas, costas de lado, cem quilos, norte-sul,
  crucifixo, side saddle, sprawl, guarda empilhada e rubber guard) e 7 de clinch, contando single
  e double leg.
- 29 finalizações por posição e papel, 29 quedas (sem contar "nenhuma").
- 25 notas. No agarrado: controle, passagem e projeção no clinch; controle e passagem no chão;
  queda e defesa; estrangulamento e articulação, ataque e defesa.
- A queda tem três fases e escolhe por direção, papel, posição, tipo e grade
  (`TakedownSelectionBoolAsset`, `0x2d8a1dc`). O passo no clinch pesa a diferença entre as notas
  dos dois (`ClinchLocoControllerAsset`, `0x2d8b05c`).

## Inferência

- Os contadores são os estágios da finalização (`submission_stage_stage_1` a `5`): a função só
  os soma e avisa quando passam de zero.
- O contra-ataque com direção sorteada serve a quem defende quando o atacante empurra, e a
  tolerância de atraso serve ao jogo em rede.
- As curvas e os tempos (`T`, `W`, `N`) chegam por asset, não estão no código.

## Lacuna

- **Animações, modelos e números da luta não estão no APK.** Os três pacotes `.big` são só de
  áudio (golpe, torcida, música). O código tem um serviço de manifesto e também leitura de OBB
  (`com.ea.ironmonkey.OBBUtilities`), e por isso infiro que o resto vinha de fora do APK. Nenhum servidor da EA foi consultado.
- O manifesto Android e o Java não foram decompilados nesta leitura: o JADX e o apktool só foram
  instalados depois. Nome do pacote e componentes foram lidos do manifesto binário.
- Nada foi executado, e a decisão da IA (como as curvas viram escolha) não foi decompilada.
