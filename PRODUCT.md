# Product

<!-- impeccable:product-schema 1 -->

## Platform

desktop

## Users

O Open Mat é um projeto pessoal, educacional e não comercial. O operador joga e valida a experiência com um DualSense, e amigos dele testam a build pública. A experiência cobre tanto aprender os controles e praticar posições quanto disputar lutas oficiais e gerir a carreira de um atleta.

## Product Purpose

Simular jiu-jitsu com e sem kimono em Godot. O jogador controla um lutador criado por ele, disputa posições e finalizações e compete pelos regulamentos da IBJJF (com e sem kimono), ADCC, UFC BJJ e UFC BJJ Opens.

## Positioning

As lutas são construídas sobre animações, dados e comportamento recuperados do UFC Undisputed 3. A simulação combina disputas posicionais, estamina, física dos corpos e regulamentos próprios de cada evento. A progressão do atleta acontece no modo carreira.

## Operating Context

- Jogo desktop em Godot. O alvo de desempenho é Apple M4 ou superior, com 60 FPS estáveis em 1080p. Windows com chip integrado roda no nível gráfico baixo. A validação do operador usa Mac e Windows com DualSense.
- O Create A Fighter avulso edita identidade e aparência. A carreira concentra atributos, divisão, overall, cartel e Mat Coins.
- Na carreira, o atleta organiza cinco blocos semanais, resolve compromissos, confere os custos e escolhe em quais eventos competir. O camp vem antes do dia de luta.

## Capabilities and Constraints

- A luta é exclusivamente de grappling, em tatames ou no bowl, sem golpes e sem grade. Rotas e animações recuperadas do original são a referência.
- O lutador do jogador, os árbitros e os corners são genéricos. Os rivais da carreira usam nomes, academias e países de rankings públicos, com rosto aproximado. O uniforme é rash guard e short, com kits da loja da carreira, ou kimono preto, azul ou branco.
- Navegação e luta aceitam DualSense, controle de Xbox, teclado, teclado com mouse e celular. Os glifos dos prompts acompanham o aparelho em uso. As opções incluem idioma e unidades, com sistema métrico em português.

## Brand Commitments

O nome do projeto é Open Mat. A apresentação da luta segue a linguagem de transmissão esportiva, com enquadramentos autorais, placar, arbitragem, replay e cerimônia de resultado.

## Evidence on Hand

- [AGENTS.md](AGENTS.md) reúne as decisões do operador e indica o guia técnico de cada pasta.
- `godot/arena/` contém a luta e a apresentação. `godot/career/` contém a carreira e suas telas. `analysis/` guarda as evidências do jogo original.

## Product Principles

- Preservar a fidelidade observada no jogo original dentro das regras de grappling do Open Mat.
- Expor custos e desgaste antes de o jogador confirmar compromissos.
- Priorizar a qualidade da experiência e validar a jogabilidade com o operador.
