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

static void applyModeState(
    an2_11::SharedViewState &view,
    const an2_11::ImageBuffer &beforeImg,
    const an2_11::ImageBuffer &afterImg,
    double width,
    double height
) {
    const an2_11::ImageBuffer &currentImg = view.showAfter ? afterImg : beforeImg;
    auto hist = currentImg.normalizedHistogram();
    (void)hist;
    (void)height;

    switch (view.mode) {
        case an2_11::CompareMode::SideBySide: {
            auto left = an2_11::linkView(view, 0.0, 0.0);
            auto right = an2_11::linkView(view, width * 0.5, 0.0);
            (void)left;
            (void)right;
            break;
        }
        case an2_11::CompareMode::Curtain: {
            auto base = an2_11::linkView(view, 0.0, 0.0);
            double splitX = an2_11::curtainSplitX(view, width);
            (void)base;
            (void)splitX;
            break;
        }
        case an2_11::CompareMode::Histogram: {
            break;
        }
        case an2_11::CompareMode::InstantToggle: {
            auto active = an2_11::linkView(view, 0.0, 0.0);
            (void)active;
            break;
        }
    }
}

int nkmain(const NkEntryState &state) {
    (void)state;

    NkWindow window;
    NkWindowConfig cfg;
    cfg.title = "AN2-11 - Comparer avant et apres";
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

    while (running && window.IsOpen()) {
        while (NkEvent *ev = events.PollEvent()) {
            (void)ev;
        }
        applyModeState(view, beforeImg, afterImg, static_cast<double>(cfg.width), static_cast<double>(cfg.height));
    }

    window.Close();
    return 0;
}
