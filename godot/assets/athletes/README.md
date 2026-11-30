# Arquivos dos atletas do roster

Uma pasta por atleta, com o `id` de `data/roster/athletes.json`
(ex.: `gordon_ryan/`). O jogo usa o que estiver lá, sem mudar código:

- `model.glb`: corpo no esqueleto do lutador (template
  `assets/caf/characters/face_00.glb`, mesmos nomes de osso e pose de repouso);
- `model.json`: opcional, relatório no formato CAF;
- `card.png`: opcional, corpo inteiro; `.jpg`/`.webp` também valem.

Contrato completo e checagem do modelo: `docs/roster.md`.
