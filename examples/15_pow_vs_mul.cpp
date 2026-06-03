#include <cmath>
#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 5'000'000;
    constexpr int REPEAT = 20;

}

int main() {
    perf::Banner("#15 pow(x,2) vs x*x");

    std::vector<float> base(N);
    for (int i = 0; i < N; ++i) {
        base[i] = 1.0f + static_cast<float>(i % 100) * 0.01f;
    }
    std::vector<float> out(N);

    volatile float exponent = 2.0f;

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        const float e = exponent;
        perf::ScopedTimer t("std::pow(x, 2) (slow)", &slow_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                out[i] = std::pow(base[i], e);
            }
            perf::DoNotOptimize(out[r % N]);
        }
    }

    {
        perf::ScopedTimer t("x * x          (fast)", &fast_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                out[i] = base[i] * base[i];
            }
            perf::DoNotOptimize(out[r % N]);
        }
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
