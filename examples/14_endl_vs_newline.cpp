#include <cstdint>
#include <cstdio>
#include <fstream>

#include "Timer.h"

namespace {

    constexpr int LINES = 200'000;
    const char *PATH_ENDL = "bench_endl.tmp";
    const char *PATH_NL = "bench_newline.tmp";

}

int main() {
    perf::Banner("#14 std::endl vs '\\n'");

    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        std::ofstream out(PATH_ENDL, std::ios::binary);
        perf::ScopedTimer t("std::endl (flush per line) (slow)", &slow_ns);
        for (int i = 0; i < LINES; ++i) {
            out << "line " << i << std::endl;
        }
    }

    {
        std::ofstream out(PATH_NL, std::ios::binary);
        perf::ScopedTimer t("'\\n' (buffered)            (fast)", &fast_ns);
        for (int i = 0; i < LINES; ++i) {
            out << "line " << i << '\n';
        }
    }

    std::remove(PATH_ENDL);
    std::remove(PATH_NL);

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
