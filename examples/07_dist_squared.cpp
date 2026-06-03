#include <cmath>
#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 16'384;
    constexpr int REPEAT = 20'000;
    constexpr float RADIUS = 10.0f;

    struct Vec3 {
        float x, y, z;
    };

    inline float DistSquared(const Vec3 &a, const Vec3 &b) {
        const float dx = a.x - b.x;
        const float dy = a.y - b.y;
        const float dz = a.z - b.z;
        return dx * dx + dy * dy + dz * dz;
    }

}

int main() {
    perf::Banner("#7 Distance vs DistSquared");

    std::vector<float> d2(N);
    std::uint32_t s = 22695477u;
    auto next = [&s]() {
        s = s * 1103515245u + 12345u;
        return static_cast<float>((s >> 16) & 0x7FFF) / 3276.7f;
    };
    const Vec3 origin{5.0f, 5.0f, 5.0f};
    for (int i = 0; i < N; ++i) {
        const Vec3 p{next(), next(), next()};
        d2[i] = DistSquared(p, origin);
    }

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("sqrt(d2) < r   (slow)", &slow_ns);
        std::int64_t inside = 0;
        for (int r = 0; r < REPEAT; ++r) {
#if defined(__clang__)
#pragma clang loop vectorize(disable) interleave(disable)
#endif
            for (int i = 0; i < N; ++i) {
                inside += std::sqrt(d2[i]) < RADIUS ? 1 : 0;
            }
        }
        perf::DoNotOptimize(inside);
    }

    {
        const float r2 = RADIUS * RADIUS;
        perf::ScopedTimer t("d2 < r*r       (fast)", &fast_ns);
        std::int64_t inside = 0;
        for (int r = 0; r < REPEAT; ++r) {
#if defined(__clang__)
#pragma clang loop vectorize(disable) interleave(disable)
#endif
            for (int i = 0; i < N; ++i) {
                inside += d2[i] < r2 ? 1 : 0;
            }
        }
        perf::DoNotOptimize(inside);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
