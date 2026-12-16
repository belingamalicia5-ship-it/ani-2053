# AN2-11 — Comparer avant et après

## Périmètre couvert
- Comparaison de deux images côte à côte avec zoom et déplacement liés.
- Rideau glissant de l'une à l'autre lorsque les images sont superposées.
- Histogramme de luminosité d'une image.
- Basculement instantané d'une image à l'autre.
- Source unique de zoom et de déplacement (`SharedViewState`) sans dupliquer la caméra de NkRef.

## Fichiers du module
- `an2-11-comparer-avant-apres/compare_an2_11.hpp` : `SharedViewState`, `ImageBuffer` (`luminanceHistogram`, `normalizedHistogram`), `LinkedView`, `linkView`, `curtainSplitX`.
- `an2-11-comparer-avant-apres/main.cpp` : intégration dans `nkmain` / `NkWindow` / `NkEvents` et traitement par mode.
