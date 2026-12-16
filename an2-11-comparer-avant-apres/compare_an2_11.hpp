#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace an2_11 {

enum class CompareMode {
    SideBySide,
    Curtain,
    Histogram,
    InstantToggle
};

// Source unique d'état de vue/zoom (pas de duplication de caméra NkRef)
struct SharedViewState {
    double zoom = 1.0;
    double panX = 0.0;
    double panY = 0.0;
    double curtainRatio = 0.5; // [0.0 .. 1.0]
    bool showAfter = false;
    CompareMode mode = CompareMode::SideBySide;

    void adjustZoom(double factor, double minZoom = 0.1, double maxZoom = 16.0) {
        zoom = std::clamp(zoom * factor, minZoom, maxZoom);
    }

    void pan(double dx, double dy) {
        panX += dx;
        panY += dy;
    }

    void resetView() {
        zoom = 1.0;
        panX = 0.0;
        panY = 0.0;
        curtainRatio = 0.5;
        showAfter = false;
    }

    void toggleBeforeAfter() {
        showAfter = !showAfter;
    }
};

struct ImageBuffer {
    int width = 0;
    int height = 0;
    // Pixels RGBA (4 octets par pixel)
    std::vector<uint8_t> rgba;

    std::array<uint32_t, 256> computeLuminanceHistogram() const {
        std::array<uint32_t, 256> hist{};
        if (width <= 0 || height <= 0 || rgba.size() < static_cast<size_t>(width) * height * 4) {
            return hist;
        }
        const size_t pixelCount = static_cast<size_t>(width) * static_cast<size_t>(height);
        for (size_t i = 0; i < pixelCount; ++i) {
            const size_t idx = i * 4;
            const double r = static_cast<double>(rgba[idx + 0]);
            const double g = static_cast<double>(rgba[idx + 1]);
            const double b = static_cast<double>(rgba[idx + 2]);
            const double lum = 0.299 * r + 0.587 * g + 0.114 * b;
            const int bin = std::clamp(static_cast<int>(std::lround(lum)), 0, 255);
            hist[static_cast<size_t>(bin)] += 1;
        }
        return hist;
    }
};

struct ViewTransform {
    double scale = 1.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
};

// Calcule la même transformation à partir de la source unique SharedViewState
inline ViewTransform computeLinkedTransform(const SharedViewState &state, double viewportOffsetX, double viewportOffsetY) {
    return ViewTransform{
        state.zoom,
        viewportOffsetX + state.panX,
        viewportOffsetY + state.panY
    };
}

} // namespace an2_11
