# Journal de bord — AN2-11 : Comparer avant et après

- **Équipe** : ANYOU BELINGA MALECIA BRENDA, NIKOBO SANDRA
- **Dépôt** : `ani-2053`
- **Sujet** : `AN2-11` — Comparer avant et après (moteur NkRef / nkentseu)

## Entrée 1 — Initialisation et conception de la source unique de vue
- Création du dossier dédié `an2-11-comparer-avant-apres/`.
- Mise en place de `SharedViewState` comme source unique pour le zoom, le déplacement, le rideau glissant et la bascule avant/après afin de ne pas dupliquer la caméra NkRef.
- Ajout du calcul d'histogramme de luminosité sur 256 niveaux (`computeLuminanceHistogram`).
