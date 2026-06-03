#include <algorithm>
#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 32'768;
    constexpr int REPEAT = 1'000;

#if defined(__clang__)
    [[clang::optnone]]
#endif
    std::int64_t SumOverThreshold(const std::vector<int> &data) {
        std::int64_t sum = 0;
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                if (data[i] >= 128) {
                    sum += data[i];
                }
            }
        }
        return sum;
    }

}

int main() {
    perf::Banner("#1 Branch prediction");

    std::vector<int> data(N);
    std::uint32_t state = 123456789u;
    for (int i = 0; i < N; ++i) {
        state = state * 1664525u + 1013904223u;
        data[i] = static_cast<int>((state >> 24) & 0xFF);
    }

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("unsorted (~50% mispredict)", &slow_ns);
        const std::int64_t s = SumOverThreshold(data);
        perf::DoNotOptimize(s);
    }

    std::sort(data.begin(), data.end());

    {
        perf::ScopedTimer t("sorted   (~99% correct)  ", &fast_ns);
        const std::int64_t s = SumOverThreshold(data);
        perf::DoNotOptimize(s);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
