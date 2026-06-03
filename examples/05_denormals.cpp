#include <cstdint>
#include <vector>

#include <pmmintrin.h>
#include <xmmintrin.h>

#include "Timer.h"

namespace {

    constexpr int N = 4096;
    constexpr int REPEAT = 4'000;

    float MacLoop(const std::vector<float> &base) {
        float sum = 0.0f;
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                sum += base[i] * base[i];
            }
            sum *= 0.5f;
        }
        return sum;
    }

}

int main() {
    perf::Banner("#5 Denormals (FTZ/DAZ)");

    std::vector<float> base(N);
    for (int i = 0; i < N; ++i) {
        base[i] = 1.0e-21f * (1.0f + 0.001f * static_cast<float>(i % 64));
    }

    std::int64_t slow_ns = 0, fast_ns = 0;

    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_OFF);
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_OFF);
    {
        perf::ScopedTimer t("subnormals on  (slow)", &slow_ns);
        const float s = MacLoop(base);
        perf::DoNotOptimize(s);
    }

    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);
    {
        perf::ScopedTimer t("FTZ/DAZ on     (fast)", &fast_ns);
        const float s = MacLoop(base);
        perf::DoNotOptimize(s);
    }

    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_OFF);
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_OFF);

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
