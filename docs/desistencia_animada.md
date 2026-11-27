# Desistência animada — 24/11/2026

O minigame antes encerrava apenas a regra e mostrava TAPOUT, mantendo o loop
de encaixe. `SubmissionFinish` acrescenta uma biblioteca nativa separada com
14 animações originais: par A/B para as sete técnicas jogáveis. O par terminal
é reproduzido uma vez, alinhado e misturado pelo mesmo mecanismo das transições,
e permanece na pose final. Os comandos continuam bloqueados até Menu reiniciar.

## Fontes e limites

Reutilizada a evidência `submission_octagon_probe`, função 0x82e32af8: o ramo
de sucesso chama 0x82d855c8 e muda o estado do lutador para 8. As saídas de
fracasso usam outro ramo (sufixos70/72), portanto não servem como desistência.

Três sondas novas com REA 6.8.0, Ghidra12.1.3, Java21.0.13+9, linguagem Xenon:

- `submission_finish_probe`: capture
  `ev_0ac2b300e1992986076233e899b2ac595b226e10d4c31b2e4b492a53cd43144b`.
  O pseudocódigo do wrapper ficou truncado por tailcall fora do recorte.
- `submission_finish_lookup_probe`: capture
  `ev_9302c76af5e0392c50a43bd56ca6f1bf5b66e07c7f93351dcdb179717d284cff`.
  Resolve o tailcall para0x82d84950 e confirma parâmetro8.
- `submission_finish_motion_probe`: capture
  `ev_daa92f3310bdcb46605e169814a05911b817ea2ea5db57d208e63da80358c288`.
  Inclui0x82d84140,0x82d84218 e0x82e96a20. Seleção final consulta tabela
  inicializada em execução; não prova o nome de cada clip por análise estática.

Os captures, perfis, hashes e pseudocódigos completos estão nos diretórios
homônimos em `analysis/motion_assets/`. Processos encerrados e cleanup verificado.
Não executado o jogo original. Pseudocódigo não é código-fonte original.

A escolha dos pares LB020/LC020/LD020/LE020/LL020/LN020/LT020 vem da combinação
do ramo terminal original com o conteúdo das poses decodificadas. No rig real,
LD020_B mantém a pelve dentro de14/8/23mm em XYZ e a mão esquerda toca/abaixa
nos frames36,68,100, com elevação entre contatos: três batidas a32quadros.
LB020_B mantém a pelve em21/17/10mm e tem contatos da mão direita em84/96/108.
LC020_B tem contatos esquerdos em24/72/120. Em comparação, LD030_B desloca a
pelve até1,151m; LD031_B até1,244m; LD050_B eleva a cabeça1,393m. Esses últimos
não foram usados como desistência. LT020 envolve também acomodação de quadril.
As trajetórias sustentam a interpretação de tap; significado visual final e
contato com corpo/tatame permanecem sujeitos ao operador.

## Reprodução e regressões

`python3 -m tools.export_submission_finish_assets` lê `common_h.mpc` e o
esqueleto001.ymx da ISO. O conversor offline
`godot/tools/build_submission_finish_library.gd` gera a AnimationLibrary
`godot/assets/submission/submission_finish.res`, sem reexportar o GLB do lutador.
O JSON adjacente registra hash do MPC e de cada leaf. Coordenadas e bind offsets
seguem a mesma conversão do exportador original do GLB.

`SubmissionFinish.install(rig)` adiciona os pares ao AnimationPlayer existente;
a operação é idempotente. `clip_for_state(state)` retorna vazio para estados
sem técnica suportada. Nunca substitui sucesso por escape genérico.

`godot/tests/run_finish_tests.gd`: 106 verificações, incluindo os 14 pares,
comprimentos originais, ausência de loop, poses finitas e três batidas do
armlock com quadril estável. A integração verifica as sete finalizações: o
resultado do minigame inicia o par, o tempo avança após o fim da luta, a pose
terminal permanece e Menu restaura o treino. Python cobre eixos, bind, root_A/B→null, paridade
dos recursos e erro explícito quando falta um papel.
