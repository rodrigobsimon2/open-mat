# Open Mat — Plano de Roster de Atletas (Modo Carreira)

## 1. Objetivo e Fonte de Dados

Estruturar o elenco base masculino do **Open Mat** com atletas reais de No-Gi, utilizando exclusivamente dados verificáveis:
* **Base de Ranking e Categorias:** [Nogipedia Rankings](https://nogipedia.com/rankings) (7 categorias masculinas).
* **Base de Biografia, Equipes e Estilo:** [BJJ Heroes](https://www.bjjheroes.com/a-z-bjj-fighters-list) e registros oficiais de competição (IBJJF, ADCC, Smoothcomp, FrameJitsu).

## 2. Regra de Seleção e Deduplicação

* Seleciona-se o **Top 10** de cada categoria masculina listada no Nogipedia (com exceção de *Bantamweight*, que lista 6 atletas).
* **Sem Duplicados:** Quando um atleta aparece rankeado em mais de uma divisão, ele permanece na primeira categoria em que aparece (de baixo para cima no peso) e o sistema avança para o próximo atleta da lista na categoria seguinte até completar 10 nomes.
  * *Casos aplicados:* **Diego Oliveira ("Pato")** e **Dorian Olivarez** ficaram em *Featherweight*; em *Lightweight*, foram pulados para incluir os posições #11 (**Adam Benayoun**) e #12 (**Huaiqing Xu**).

## 3. Distribuição Final do Elenco (66 Atletas Únicos)

| Categoria (Nogipedia) | Atletas Únicos |
| :--- | :---: |
| **Men's Bantamweight** | 6 |
| **Men's Featherweight** | 10 |
| **Men's Lightweight** | 10 |
| **Men's Welterweight** | 10 |
| **Men's Middleweight** | 10 |
| **Men's Light Heavyweight** | 10 |
| **Men's Heavyweight** | 10 |
| **Total** | **66** |

## 4. Padrão de Ficha de Cada Atleta (`docs/roster_atletas.md`)

Cada entrada segue um formato uniforme para facilitar a futura conversão em recursos/JSON no Godot:
* **Nome (Apelido)**
* **País**
* **Academia / Equipe**
* **Estilo de Luta** (arquétipo principal para a IA `OpponentBrain`)
* **Técnicas Assinatura** (golpes e posições mais recorrentes em competição)
* **Background** (resumo factual da formação e principais conquistas)