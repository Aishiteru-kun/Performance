#include <cstdint>
#include <string>

#include "Timer.h"

namespace {

    constexpr int N = 40'000;

    volatile std::size_t g_sink = 0;

#if defined(__clang__) || defined(__GNUC__)
    [[gnu::noinline]]
#endif
    std::size_t StringLength(const char *s) {
        std::size_t n = 0;
        while (s[n] != '\0') {
            ++n;
        }
        g_sink = n;
        return n;
    }

}

int main() {
    perf::Banner("#8 Schlemiel the Painter (strlen in loop)");

    std::string str(N, 'x');
    const char *s = str.c_str();

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("strlen in condition -> O(N^2) (slow)", &slow_ns);
        std::int64_t acc = 0;
        for (std::size_t i = 0; i < StringLength(s); ++i) {
            acc += s[i];
        }
        perf::DoNotOptimize(acc);
    }

    {
        perf::ScopedTimer t("length hoisted      -> O(N)   (fast)", &fast_ns);
        std::int64_t acc = 0;
        const std::size_t len = StringLength(s);
        for (std::size_t i = 0; i < len; ++i) {
            acc += s[i];
        }
        perf::DoNotOptimize(acc);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
