#pragma once

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

namespace perf {

    template<typename T>
    inline void DoNotOptimize(const T &value) {
#if defined(__clang__) || defined(__GNUC__)
        asm volatile("" : : "r,m"(value) : "memory");
#else
        volatile const T sink = value;
        (void) sink;
#endif
    }

    inline void ClobberMemory() {
#if defined(__clang__) || defined(__GNUC__)
        asm volatile("" : : : "memory");
#endif
    }

    inline void PrintDuration(std::ostream &os, std::int64_t ns) {
        const double d = static_cast<double>(ns);
        if (ns < 1'000) {
            os << d << " ns";
        } else if (ns < 1'000'000) {
            os << d / 1e3 << " us";
        } else if (ns < 1'000'000'000) {
            os << d / 1e6 << " ms";
        } else {
            os << d / 1e9 << " s";
        }
    }

    class ScopedTimer {
    public:
        explicit ScopedTimer(std::string label, std::int64_t *out_ns = nullptr) :
            label_(std::move(label)), out_ns_(out_ns), start_(Clock::now()) {}

        ~ScopedTimer() {
            const auto end = Clock::now();
            const std::int64_t ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start_).count();
            if (out_ns_) {
                *out_ns_ = ns;
            }
            std::cout << "  [" << label_ << "] ";
            PrintDuration(std::cout, ns);
            std::cout << '\n';
        }

        ScopedTimer(const ScopedTimer &) = delete;
        ScopedTimer &operator=(const ScopedTimer &) = delete;

    private:
        using Clock = std::chrono::steady_clock;

        std::string label_;
        std::int64_t *out_ns_;
        Clock::time_point start_;
    };

    inline void PrintSpeedup(std::int64_t slow_ns, std::int64_t fast_ns) {
        if (fast_ns <= 0) {
            return;
        }
        const double ratio = static_cast<double>(slow_ns) / static_cast<double>(fast_ns);
        std::cout << "  => speedup x" << ratio << "\n\n";
    }

    inline void Banner(const std::string &title) { std::cout << "==== " << title << " ====\n"; }

}
