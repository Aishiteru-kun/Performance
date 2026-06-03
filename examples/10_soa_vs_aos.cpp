#include <cstdint>
#include <vector>

#include "Timer.h"

namespace {

    constexpr int N = 4'000'000;
    constexpr int REPEAT = 60;

    struct Vec3 {
        float x, y, z;
    };

    struct Particle {
        Vec3 pos;
        Vec3 vel;
        float mass;
        bool alive;
        char pad[19];
    };

    struct ParticlesSoA {
        std::vector<Vec3> pos;
        std::vector<Vec3> vel;
    };

}

int main() {
    perf::Banner("#10 SoA vs AoS");

    std::vector<Particle> aos(N);
    ParticlesSoA soa;
    soa.pos.resize(N);
    soa.vel.resize(N);
    for (int i = 0; i < N; ++i) {
        const Vec3 p{static_cast<float>(i), 0.0f, 0.0f};
        aos[i].pos = p;
        soa.pos[i] = p;
    }

    const Vec3 step{0.5f, -0.25f, 0.1f};
    std::int64_t slow_ns = 0, fast_ns = 0;

    {
        perf::ScopedTimer t("AoS: update pos, pull whole struct (slow)", &slow_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                aos[i].pos.x += step.x;
                aos[i].pos.y += step.y;
                aos[i].pos.z += step.z;
            }
            perf::ClobberMemory();
        }
        perf::DoNotOptimize(aos[0].pos.x);
    }

    {
        perf::ScopedTimer t("SoA: pos[] tightly packed          (fast)", &fast_ns);
        for (int r = 0; r < REPEAT; ++r) {
            for (int i = 0; i < N; ++i) {
                soa.pos[i].x += step.x;
                soa.pos[i].y += step.y;
                soa.pos[i].z += step.z;
            }
            perf::ClobberMemory();
        }
        perf::DoNotOptimize(soa.pos[0].x);
    }

    perf::PrintSpeedup(slow_ns, fast_ns);
    return 0;
}
