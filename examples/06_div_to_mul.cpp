#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 8'192;
    constexpr int REPEAT = 40'000;
    constexpr float D = 3.14159f;

}

int main() {
    perf::Banner("#6 Division -> reciprocal multiply");

    std::vector<float> arr(N);
    for (int i = 0; i < N; ++i) {
        arr[i] = static_cast<float>(i % 1000) + 1.0f;
    }
    std::vector<float> work(N);

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("division arr[i] / 3.14159f (slow)", &slow_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                work[i] = arr[i] / D;
            }
            perf::DoNotOptimize(work[r % N]);
        }
    }

    {
        const float inv = 1.0f / D;
        perf::ScopedTimer t("multiply arr[i] * inv      (fast)", &fast_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                work[i] = arr[i] * inv;
            }
            perf::DoNotOptimize(work[r % N]);
        }
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
