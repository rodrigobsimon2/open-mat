# Product

<!-- impeccable:product-schema 1 -->

## Platform

desktop

## Users

O Open Mat é um projeto pessoal, educacional e não comercial. O operador joga e valida a experiência com um DualSense. A experiência cobre tanto aprender os controles e praticar posições quanto disputar lutas oficiais e gerir a carreira de um atleta.

## Product Purpose

Simular jiu-jitsu sem kimono em Godot. O jogador controla um lutador genérico, disputa posições e finalizações e compete pelos regulamentos de IBJJF No-Gi, ADCC, UFC BJJ e UFC BJJ Opens.

## Positioning

As lutas são construídas sobre animações, dados e comportamento recuperados do UFC Undisputed 3. A simulação combina disputas posicionais, estamina, física dos corpos e regulamentos próprios de cada evento. A progressão do atleta acontece no modo carreira.

## Operating Context

- Jogo desktop em Godot. O alvo de desempenho é Apple M4 ou superior, com 60 FPS estáveis em 1080p. A validação do operador usa Mac e Windows com DualSense.
- O Create A Fighter avulso edita identidade e aparência. A carreira concentra atributos, divisão, overall, cartel e SP.
- Na carreira, o atleta organiza cinco blocos semanais, resolve compromissos, confere os custos e escolhe em quais eventos competir. O camp vem antes do dia de luta.

## Capabilities and Constraints

- A luta é exclusivamente de grappling sem kimono, em tatames ou no bowl, sem golpes e sem grade. Rotas e animações recuperadas do original são a referência.
- Lutadores, árbitros e corners são genéricos. A personalização de uniforme usa rash guard e short, com kits adquiridos na loja da carreira.
- Navegação e luta usam somente o controle. Os prompts usam glifos DualSense. As opções incluem idioma e unidades, com sistema métrico em português.

## Brand Commitments

O nome do projeto é Open Mat. A apresentação da luta segue a linguagem de transmissão esportiva, com enquadramentos autorais, placar, arbitragem, replay e cerimônia de resultado.

## Evidence on Hand

- [AGENTS.md](AGENTS.md) reúne as decisões do operador, a documentação técnica e as regras de validação.
- `godot/arena/` contém a luta e a apresentação. `godot/career/` contém a carreira e suas telas. `analysis/` guarda as evidências do jogo original.

## Product Principles

- Preservar a fidelidade observada no jogo original dentro das regras de grappling do Open Mat.
- Expor custos e desgaste antes de o jogador confirmar compromissos.
- Priorizar a qualidade da experiência e validar a jogabilidade com o operador.
