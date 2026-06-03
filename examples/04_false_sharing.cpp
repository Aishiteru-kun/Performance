#include <atomic>
#include <cstdint>
#include <thread>

#include "Timer.h"

namespace {

    constexpr std::int64_t ITER = 50'000'000;

    struct SharedLine {
        std::atomic<std::int64_t> a{0};
        std::atomic<std::int64_t> b{0};
    };

    struct PaddedLines {
        alignas(64) std::atomic<std::int64_t> a{0};
        alignas(64) std::atomic<std::int64_t> b{0};
    };

    template<typename Counters>
    void Hammer(Counters &c) {
        std::thread t1([&c] {
            for (std::int64_t i = 0; i < ITER; ++i) {
                c.a.fetch_add(1, std::memory_order_relaxed);
            }
        });
        std::thread t2([&c] {
            for (std::int64_t i = 0; i < ITER; ++i) {
                c.b.fetch_add(1, std::memory_order_relaxed);
            }
        });
        t1.join();
        t2.join();
    }

}

int main() {
    perf::Banner("#4 False sharing");

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        SharedLine c;
        perf::ScopedTimer t("shared cache line (false sharing)", &slow_ns);
        Hammer(c);
        perf::DoNotOptimize(c.a.load());
        perf::DoNotOptimize(c.b.load());
    }

    {
        PaddedLines c;
        perf::ScopedTimer t("separate lines (alignas(64))     ", &fast_ns);
        Hammer(c);
        perf::DoNotOptimize(c.a.load());
        perf::DoNotOptimize(c.b.load());
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
