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

struct SharedViewState {
    double zoom = 1.0;
    double panX = 0.0;
    double panY = 0.0;
    double curtainPos = 0.5;
    bool showAfter = false;
    CompareMode mode = CompareMode::SideBySide;

    void setZoom(double z) {
        zoom = std::clamp(z, 0.1, 16.0);
    }

    void moveBy(double dx, double dy) {
        panX += dx;
        panY += dy;
    }

    void setCurtainPos(double pos) {
        curtainPos = std::clamp(pos, 0.0, 1.0);
    }

    void toggleInstant() {
        showAfter = !showAfter;
    }
};

struct ImageBuffer {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> rgba;

    std::array<uint32_t, 256> luminanceHistogram() const {
        std::array<uint32_t, 256> hist{};
        if (width <= 0 || height <= 0 || rgba.size() < static_cast<size_t>(width) * height * 4) {
            return hist;
        }
        const size_t n = static_cast<size_t>(width) * static_cast<size_t>(height);
        for (size_t i = 0; i < n; ++i) {
            const size_t p = i * 4;
            const double lum = 0.299 * rgba[p] + 0.587 * rgba[p + 1] + 0.114 * rgba[p + 2];
            const int bin = std::clamp(static_cast<int>(std::lround(lum)), 0, 255);
            hist[static_cast<size_t>(bin)] += 1;
        }
        return hist;
    }

    std::array<double, 256> normalizedHistogram() const {
        std::array<double, 256> norm{};
        const auto raw = luminanceHistogram();
        const uint32_t maxVal = *std::max_element(raw.begin(), raw.end());
        if (maxVal == 0) {
            return norm;
        }
        for (size_t i = 0; i < 256; ++i) {
            norm[i] = static_cast<double>(raw[i]) / static_cast<double>(maxVal);
        }
        return norm;
    }
};

struct LinkedView {
    double zoom = 1.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
};

inline LinkedView linkView(const SharedViewState &src, double baseX, double baseY) {
    return LinkedView{src.zoom, baseX + src.panX, baseY + src.panY};
}

inline double curtainSplitX(const SharedViewState &src, double width) {
    return src.curtainPos * width;
}

} // namespace an2_11
