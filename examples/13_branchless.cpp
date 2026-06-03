#include <cstdint>
#include <iostream>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 64'000'000;

#if defined(__clang__)
    [[clang::optnone]]
#endif
    std::int64_t BranchyMin(const std::vector<int> &a, const std::vector<int> &b) {
        std::int64_t acc = 0;
        for (int i = 0; i < N; ++i) {
            int m;
            if (a[i] < b[i]) {
                m = a[i];
            } else {
                m = b[i];
            }
            acc += m;
        }
        return acc;
    }

}

int main() {
    perf::Banner("#13 Branchless (cmov)");

    std::vector<int> a(N), b(N);
    std::uint32_t s = 2654435761u;
    auto next = [&s]() {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return static_cast<int>(s & 0x7FFFFFFF);
    };
    for (int i = 0; i < N; ++i) {
        a[i] = next();
        b[i] = next();
    }

    std::int64_t branchy_ns = 0, ternary_ns = 0, bittrick_ns = 0;

    {
        perf::ScopedTimer t("branch (optnone)    ", &branchy_ns);
        const std::int64_t acc = BranchyMin(a, b);
        perf::DoNotOptimize(acc);
    }

    {
        perf::ScopedTimer t("ternary min -> cmov ", &ternary_ns);
        std::int64_t acc = 0;
        for (int i = 0; i < N; ++i) {
            acc += (a[i] < b[i]) ? a[i] : b[i];
        }
        perf::DoNotOptimize(acc);
    }

    {
        perf::ScopedTimer t("manual bit trick    ", &bittrick_ns);
        std::int64_t acc = 0;
        for (int i = 0; i < N; ++i) {
            const int x = a[i], y = b[i];
            acc += y ^ ((x ^ y) & -static_cast<int>(x < y));
        }
        perf::DoNotOptimize(acc);
    }

    std::cout << "  (ternary and bit trick are ~equal; branch is slower)\n";
    perf::PrintSpeedup(branchy_ns, ternary_ns);
    return 0;
}
