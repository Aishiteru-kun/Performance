#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 4'000'000;
    constexpr int REPEAT = 50;

}

int main() {
    perf::Banner("#9 Integer div/mod by power of two");

    std::vector<std::uint32_t> data(N);
    std::uint32_t s = 777u;
    for (int i = 0; i < N; ++i) {
        s = s * 1664525u + 1013904223u;
        data[i] = s;
    }

    volatile std::uint32_t divisor = 8u;
    volatile std::uint32_t modulus = 8u;

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        const std::uint32_t d = divisor;
        const std::uint32_t m = modulus;
        perf::ScopedTimer t("div/mod    x / d, x % m (slow)", &slow_ns);
        std::uint64_t acc = 0;
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                acc += data[i] / d + data[i] % m;
            }
        }
        perf::DoNotOptimize(acc);
    }

    {
        perf::ScopedTimer t("shift/mask x >> 3, x & 7 (fast)", &fast_ns);
        std::uint64_t acc = 0;
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                acc += (data[i] >> 3) + (data[i] & 7u);
            }
        }
        perf::DoNotOptimize(acc);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
