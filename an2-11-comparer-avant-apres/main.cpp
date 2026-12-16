#include "NKWindow/NKWindow.h"
#include "NKWindow/NKMain.h"
#include "NKEvent/NkWindowEvent.h"

// Sur la machine disposant du kit complet Nkentseu, inclure ici les en-tetes
// clavier/souris/molette et canvas (ex. NkKeyboardEvent.h, NkMouseEvent.h, NKCanvas).

#include "compare_an2_11.hpp"

#include <cstdio>

using namespace nkentseu;

NKENTSEU_DEFINE_APP_DATA(([]() {
    NkAppData d{};
    d.appName = "AN2-11 Comparer avant et apres";
    d.appVersion = "0.3.0";
    return d;
})());

static void printLiveSummary(const an2_11::LiveFrameState &live, int step) {
    const char *modeName = "SideBySide";
    switch (live.mode) {
        case an2_11::CompareMode::SideBySide:    modeName = "SideBySide"; break;
        case an2_11::CompareMode::Curtain:       modeName = "Curtain"; break;
        case an2_11::CompareMode::Histogram:     modeName = "Histogram"; break;
        case an2_11::CompareMode::InstantToggle: modeName = "InstantToggle"; break;
    }

    double peak = 0.0;
    size_t peakBin = 0;
    for (size_t i = 0; i < live.histogram.size(); ++i) {
        if (live.histogram[i] > peak) {
            peak = live.histogram[i];
            peakBin = i;
        }
    }

    std::printf(
        "[LIVE #%d] mode=%s | image=%s | zoom=%.2f | pan=(%.1f, %.1f) | left=(%.2f, %.1f, %.1f) | right=(%.2f, %.1f, %.1f) | splitX=%.1f | histPeak=%.2f@%zu\n",
        step,
        modeName,
        live.showingAfter ? "APRES" : "AVANT",
        live.leftView.zoom,
        live.leftView.offsetX,
        live.leftView.offsetY,
        live.leftView.zoom,
        live.leftView.offsetX,
        live.leftView.offsetY,
        live.rightView.zoom,
        live.rightView.offsetX,
        live.rightView.offsetY,
        live.splitX,
        peak,
        peakBin
    );
}

static void handleInteractiveEvent(NkEvent *ev, an2_11::SharedViewState &view) {
    if (!ev) {
        return;
    }
    // Points d'entree prepares pour les evenements clavier / souris / molette :
    // - Bascule instantanee : view.toggleInstant();
    // - Zoom lie : view.zoomBy(1.1); / view.zoomBy(0.9);
    // - Deplacement lie : view.moveBy(dx, dy);
    // - Rideau glissant : view.slideCurtainBy(0.05); / view.setCurtainPos(x / width);
    // - Changement de mode : view.setMode(an2_11::CompareMode::...);
    (void)view;
}

static void renderLiveFrame(
    NkWindow &window,
    const an2_11::LiveFrameState &live,
    const an2_11::ImageBuffer &beforeImg,
    const an2_11::ImageBuffer &afterImg
) {
    (void)window;
    (void)live;
    (void)beforeImg;
    (void)afterImg;
    // Sur la machine avec NkCanvas :
    // 1. Effacer le canevas.
    // 2. Selon live.mode :
    //    - SideBySide : dessiner beforeImg avec live.leftView et afterImg avec live.rightView.
    //    - Curtain : superposer beforeImg et afterImg avec separation verticale a live.splitX (live.overlayView).
    //    - Histogram : tracer les 256 barres de live.histogram de l'image active (live.showingAfter).
    //    - InstantToggle : afficher l'image active (afterImg si live.showingAfter, sinon beforeImg).
    // 3. Presenter la frame a l'ecran.
}

static void stepLiveSimulation(an2_11::SharedViewState &view, int step) {
    if (step % 4 == 1) {
        view.setMode(an2_11::CompareMode::SideBySide);
        view.zoomBy(1.1);
        view.moveBy(4.0, 2.0);
    } else if (step % 4 == 2) {
        view.setMode(an2_11::CompareMode::Curtain);
        view.slideCurtainBy(0.1);
    } else if (step % 4 == 3) {
        view.setMode(an2_11::CompareMode::Histogram);
        view.toggleInstant();
    } else {
        view.setMode(an2_11::CompareMode::InstantToggle);
        view.toggleInstant();
    }
}

int nkmain(const NkEntryState &state) {
    (void)state;

    NkWindow window;
    NkWindowConfig cfg;
    cfg.title = "AN2-11 - Comparer avant et apres (Live)";
    cfg.width = 1280;
    cfg.height = 720;

    if (!window.Create(cfg)) {
        return -1;
    }

    an2_11::SharedViewState view;
    an2_11::ImageBuffer beforeImg{64, 64, std::vector<uint8_t>(64 * 64 * 4, 80)};
    an2_11::ImageBuffer afterImg{64, 64, std::vector<uint8_t>(64 * 64 * 4, 170)};

    bool running = true;
    auto &events = NkEvents();
    events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        running = false;
    });

    int step = 0;
    while (running && window.IsOpen()) {
        while (NkEvent *ev = events.PollEvent()) {
            handleInteractiveEvent(ev, view);
        }
        ++step;
        stepLiveSimulation(view, step);

        const an2_11::LiveFrameState live = an2_11::evaluateLiveFrame(
            view,
            beforeImg,
            afterImg,
            static_cast<double>(cfg.width),
            static_cast<double>(cfg.height)
        );
        renderLiveFrame(window, live, beforeImg, afterImg);
        printLiveSummary(live, step);
        if (step >= 8) {
            running = false;
        }
    }

    window.Close();
    return 0;
}
