#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 512;

    inline float &At(std::vector<float> &m, int r, int c) { return m[static_cast<std::size_t>(r) * N + c]; }

}

int main() {
    perf::Banner("#3 Matrix multiply: ijk vs ikj");

    std::vector<float> A(static_cast<std::size_t>(N) * N);
    std::vector<float> B(static_cast<std::size_t>(N) * N);

    std::uint32_t s = 2463534242u;
    auto next = [&s]() {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return static_cast<float>(s & 0xFFFF) / 65535.0f;
    };
    for (auto &v: A)
        v = next();
    for (auto &v: B)
        v = next();

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        std::vector<float> C(static_cast<std::size_t>(N) * N, 0.0f);
        perf::ScopedTimer t("ijk - B column access (slow)", &slow_ns);
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                float acc = 0.0f;
                for (int k = 0; k < N; ++k) {
                    acc += At(A, i, k) * At(B, k, j);
                }
                At(C, i, j) = acc;
            }
        }
        perf::DoNotOptimize(C[0]);
        perf::ClobberMemory();
    }

    {
        std::vector<float> C(static_cast<std::size_t>(N) * N, 0.0f);
        perf::ScopedTimer t("ikj - B row access    (fast)", &fast_ns);
        for (int i = 0; i < N; ++i) {
            for (int k = 0; k < N; ++k) {
                const float a = At(A, i, k);
                for (int j = 0; j < N; ++j) {
                    At(C, i, j) += a * At(B, k, j);
                }
            }
        }
        perf::DoNotOptimize(C[0]);
        perf::ClobberMemory();
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
