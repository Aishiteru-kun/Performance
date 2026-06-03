#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 20'000'000;

}

int main() {
    perf::Banner("#12 vector reserve");

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("without reserve (~log2 N reallocs) (slow)", &slow_ns);
        std::vector<int> v;
        for (int i = 0; i < N; ++i) {
            v.push_back(i);
        }
        perf::DoNotOptimize(v.data());
    }

    {
        perf::ScopedTimer t("reserve(N) upfront                (fast)", &fast_ns);
        std::vector<int> v;
        v.reserve(N);
        for (int i = 0; i < N; ++i) {
            v.push_back(i);
        }
        perf::DoNotOptimize(v.data());
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
