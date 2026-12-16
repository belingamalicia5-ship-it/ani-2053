#include "NKWindow/NKWindow.h"
#include "NKWindow/NKMain.h"
#include "NKEvent/NkWindowEvent.h"

#include "compare_an2_11.hpp"

using namespace nkentseu;

NKENTSEU_DEFINE_APP_DATA(([]() {
    NkAppData d{};
    d.appName = "AN2-11 Comparer avant et apres";
    d.appVersion = "0.1.0";
    return d;
})());

int nkmain(const NkEntryState &state) {
    (void)state;

    NkWindow window;
    NkWindowConfig cfg;
    cfg.title = "AN2-11 - Comparer avant et apres (NkRef)";
    cfg.width = 1280;
    cfg.height = 720;

    if (!window.Create(cfg)) {
        return -1;
    }

    // Source unique d'etat de vue (pas de duplication de camera NkRef)
    an2_11::SharedViewState viewState;
    an2_11::ImageBuffer beforeImage;
    an2_11::ImageBuffer afterImage;

    // Exemple d'initialisation de tampons test (64x64 RGBA)
    beforeImage.width = 64;
    beforeImage.height = 64;
    beforeImage.rgba.assign(static_cast<size_t>(64) * 64 * 4, 90);

    afterImage.width = 64;
    afterImage.height = 64;
    afterImage.rgba.assign(static_cast<size_t>(64) * 64 * 4, 180);

    auto histBefore = beforeImage.computeLuminanceHistogram();
    auto histAfter = afterImage.computeLuminanceHistogram();
    (void)histBefore;
    (void)histAfter;

    bool running = true;
    auto &events = NkEvents();
    events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        running = false;
    });

    while (running && window.IsOpen()) {
        while (NkEvent *ev = events.PollEvent()) {
            (void)ev;
            // Brancher ici les commandes de vue sur viewState :
            // - zoom/pan -> viewState.adjustZoom(...), viewState.pan(...)
            // - rideau -> viewState.curtainRatio
            // - bascule instantanee -> viewState.toggleBeforeAfter()
            // - modes -> viewState.mode (SideBySide, Curtain, Histogram, InstantToggle)
        }

        // Transformations liees calculees depuis la source unique viewState
        auto leftTransform = an2_11::computeLinkedTransform(viewState, 0.0, 0.0);
        auto rightTransform = an2_11::computeLinkedTransform(viewState, static_cast<double>(cfg.width) * 0.5, 0.0);
        (void)leftTransform;
        (void)rightTransform;
    }

    window.Close();
    return 0;
}
