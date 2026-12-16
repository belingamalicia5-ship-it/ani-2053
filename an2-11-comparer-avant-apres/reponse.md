# AN2-11 — Comparer avant et après

## Périmètre couvert
- Comparaison de deux images côte à côte avec zoom et déplacement liés (`SharedViewState`, `LinkedView`, `linkView`).
- Rideau glissant de l'une à l'autre lorsque les images sont superposées (`curtainPos`, `slideCurtainBy`, `curtainSplitX`).
- Histogramme de luminosité d'une image sur 256 niveaux normalisés (`luminanceHistogram`, `normalizedHistogram`).
- Basculement instantané d'une image à l'autre (`showAfter`, `toggleInstant`).
- Source unique de zoom et de déplacement (`SharedViewState`) sans dupliquer la caméra de NkRef.
- Évaluation de l'état en direct (`LiveFrameState`, `evaluateLiveFrame`) et suivi dans la boucle principale (`stepLiveSimulation`, `printLiveSummary`, `v0.3.0`).

## Fichiers du module
- `an2-11-comparer-avant-apres/compare_an2_11.hpp` : `CompareMode`, `SharedViewState`, `ImageBuffer`, `LinkedView`, `linkView`, `curtainSplitX`, `LiveFrameState`, `evaluateLiveFrame`.
- `an2-11-comparer-avant-apres/main.cpp` : intégration dans `nkmain` / `NkWindow` / `NkEvents` et simulation/affichage en direct.
- `an2-11-comparer-avant-apres/reponse.md` : synthèse du périmètre et des fichiers du module.
