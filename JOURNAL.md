# Journal de bord — AN2-11

Binome : ANYOU BELINGA MALECIA BRENDA, NIKOBO SANDRA
Depot : ani-2053

- Mise en place de `SharedViewState` comme source unique de zoom et de deplacement.
- Ajout des modes cote a cote, rideau glissant, histogramme de luminosite et bascule instantanee.
- Structuration du traitement par mode dans `main.cpp` a partir de la source unique `SharedViewState`.
- Ajout de `normalizedHistogram()` et selection de l'image active selon `showAfter` dans `main.cpp`.
- Ajout de `an2-11-comparer-avant-apres/reponse.md` résumant le module AN2-11.
- Ajout de `zoomBy()`, `slideCurtainBy()`, `setMode()` et `evaluateLiveFrame()` pour la comparaison en direct (`v0.2.0`).
- Ajout de `stepLiveSimulation()` et `printLiveSummary()` dans `an2-11-comparer-avant-apres/main.cpp` pour afficher en direct l'evolution des modes, de la vue liee, du rideau, de la bascule avant/apres et de l'histogramme (`v0.3.0`).
- Mise a jour de `an2-11-comparer-avant-apres/reponse.md` et validation de la logique en direct (`v0.3.0`) par compilation et execution de test (`TEST_AN2_11_OK`).
- Structuration de `handleInteractiveEvent()` et `renderLiveFrame()` dans `an2-11-comparer-avant-apres/main.cpp` pour la liaison clavier/souris et `NkCanvas` (`v0.3.0`).
- Finalisation du guide de branchement `NkCanvas`/`NKEvent`, du scenario de demonstration en live (`v0.3.0`) et de la procedure de publication sur `origin/main` pour le module AN2-11.
