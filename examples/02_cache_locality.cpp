#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 4096;

}

int main() {
    perf::Banner("#2 Cache locality (loop order)");

    std::vector<int> a(static_cast<std::size_t>(N) * N, 1);

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("row-major    a[i*N + j] (fast)", &fast_ns);
        std::int64_t sum = 0;
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                sum += a[static_cast<std::size_t>(i) * N + j];
            }
        }
        perf::DoNotOptimize(sum);
    }

    {
        perf::ScopedTimer t("column-major a[i*N + j] (slow)", &slow_ns);
        std::int64_t sum = 0;
        for (int j = 0; j < N; ++j) {
            for (int i = 0; i < N; ++i) {
                sum += a[static_cast<std::size_t>(i) * N + j];
            }
        }
        perf::DoNotOptimize(sum);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
