#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int OUTER = 200'000;
    constexpr int INNER = 256;

}

int main() {
    perf::Banner("#11 Allocation in hot loop");

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("new vector each iter (malloc/free) (slow)", &slow_ns);
        std::int64_t acc = 0;
        for (int o = 0; o < OUTER; ++o) {
            std::vector<int> tmp;
            for (int i = 0; i < INNER; ++i) {
                tmp.push_back(o + i);
            }
            acc += tmp.back();
            perf::DoNotOptimize(acc);
        }
    }

    {
        perf::ScopedTimer t("buffer outside + clear()          (fast)", &fast_ns);
        std::int64_t acc = 0;
        std::vector<int> tmp;
        for (int o = 0; o < OUTER; ++o) {
            tmp.clear();
            for (int i = 0; i < INNER; ++i) {
                tmp.push_back(o + i);
            }
            acc += tmp.back();
            perf::DoNotOptimize(acc);
        }
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
