# Minigame de finalizações e estamina de grappling

O protótipo agora executa a disputa de finalização durante a posição encaixada,
com octógono, barras de ataque/defesa, progresso, fuga e tapout. O escopo jogável
é o modelo **SUBMIT_LINEAR** das finalizações já disponíveis na arena.

## Controles e uso

O jogo é exclusivo para controle. Não há atalhos de teclado.

- L1+X inicia a técnica principal; L1+Triângulo inicia a alternativa quando
  disponível. Na montada: katagatame e armlock, respectivamente.
- Após terminar a animação de entrada, use somente RS para
  levar a barra azul até a vermelha. A sobreposição aumenta a pressão;
  separação favorece a fuga. A barra azul diminui progressivamente.
- L3 solta a finalização. Também funciona com estamina zerada.
- Tapout reproduz a desistência do oponente uma vez e encerra a luta.
  A pose terminal permanece até Menu/Start reiniciar posições e estamina.
  Clips e evidências: [desistencia_animada.md](desistencia_animada.md).
- No editor, `GrapplingArena.train_submission_defense = true` habilita treino
  defensivo: o jogador controla a barra vermelha e a IA persegue com a azul.

O oponente automático usa movimento determinístico e reação limitada pelo QI
do perfil; essa IA é uma adaptação de treino. O cronômetro começa no encaixe,
nunca durante a animação de entrada. A fuga executa a saída animada da posição
e a luta continua. Nenhum esforço ativo recebe regeneração simultânea.

## Evidência REA/Ghidra

Análise nova em `analysis/motion_assets/submission_playable_probe/`:

- REA 6.8.0, Ghidra 12.1.3, Java 21.0.13+9, linguagem
  `PowerPC:BE:64:Xenon`. Reutilizada a instalação principal.
- Capture `ev_55b7e5435df6cf0cbf94e88f78205980c991c64341c304aa498f4a58a12ca8e3`;
  decompilação `ev_7c438e36e826ced14cf75257a58d2ef2d234595d276d9a1d0390e8900306fd28`.
- Carrier SHA-256
  `4f8d22c22fc13b8784adf4751aaba8c0eb07fcbe0360094a7b4c846ba9170d36`;
  9 funções solicitadas como sementes, 34 funções exportadas, zero falhas
  de exportação. Isso não implica ausência de limitações no pseudocódigo.
- Processo finalizado com código 0, grupo verificado e diretório temporário
  removido. O CLI fechou seus recursos; não ficou análise em execução.
- Identidade do XEX, imagem, carrier, endereços, constantes e lacunas em
  `findings.json`. Capture completo em `capture.json`; export da sessão MCP
  em `analysis/evidence/submission_playable.session.bundle.json`.

Observações estáticas confirmadas:

| Endereço | Observação usada no protótipo |
| --- | --- |
| `0x82cf5420` | Lê magnitude e ângulo dos dois RS e preserva ângulo na zona morta |
| `0x82cf5d50` | Divide interseção angular pela largura da menor barra; sobreposição parcial conta |
| `0x82cf3450` | Medidor termina em -100 ou +100 |
| `0x82cf35d8` | Coeficientes por finalização S00..S27 e papel A/B |
| `0x82eddc80` | Consulta genérica de parâmetros; não comprova enum de força/QI |

Também reutilizadas as sondas `sub_octagon_math_probe`, `sub_math_probe` e
`stand_clinch_stamina_probe`: barra atacante decrescente (`0x82cf5b58`),
20 estágios e suavização (`0x82e32408`/`0x82e31d98`), escores ponderados pela
fração atual/teto (`0x82cf3ff8`) e estamina de dois níveis (`0x82c79db8`).
IDs de Evidence dessas sondas estão no novo `findings.json`.

## Adaptação e limites

A constante de deadzone em `0x8333b824` contém aproximadamente 0,7. As
constantes de larguras/velocidades consultadas em `0x8333b7xx/0x8333b9xx`
estão zeradas na imagem estática: recebem parâmetros em execução. Por isso,
as taxas, larguras, redução de barra, IA e pesos de atributos são valores
de balanceamento explícitos em `SubmissionOctagon`/`GrapplingEffort`, não
uma alegação de equivalência numérica com o jogo original.

Os sete atributos são força, QI de luta, ataque/defesa de grappling,
ataque/defesa de finalizações e cardio. Perfis de demonstração distintos em
`godot/grappling/profiles/blue_grappler.tres` e `red_grappler.tres`; não são
notas oficiais do lutador cujo modelo visual foi usado. O inspector permite
editar os recursos. Cardio altera capacidade, recuperação e custos; os
escores de transição e estamina também alteram a janela de defesa.
Fórmulas e proveniência detalhadas em [atributos_grappling.md](atributos_grappling.md).

O octógono mostra estágios 00..19, enquanto os lutadores mantêm os clipes de
hold pareados já existentes. Não foi implementado o blend esquelético original
dos 20 estágios nem o sistema de escolhas `SUBMIT_ISOLATION`. Não foi executado
o jogo Xbox 360. Testes headless não substituem a validação visual do operador.

## Verificação

`./tools/test` inclui regras, atributos, matemática do minigame e integração
com a cena real. Testa zona morta, wrap angular, sobreposição parcial, redução
da barra, limites de medidor, invariância de tempo, escores sob fadiga, consumo
sem recuperação simultânea, entrada suspensa, fuga sem estamina, tapout,
reinício, bloqueio de teclado, HUD, treino defensivo e resultados atingíveis contra a IA.

Validação humana pendente: visibilidade do octógono, leitura das barras,
controle DualSense, ritmo da disputa e adequação dos pesos para no-gi.
