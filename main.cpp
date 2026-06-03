#include <iostream>

int main() {
    std::cout << "Performance - low-level performance microbenchmarks\n"
                 "Build and run a specific example (target = file name without extension):\n\n"
                 "   01_branch_prediction    - branch prediction (sorted vs unsorted)\n"
                 "   02_cache_locality       - nested loop order\n"
                 "   03_matrix_multiply_ikj  - matrix multiply ijk vs ikj\n"
                 "   04_false_sharing        - false sharing of a cache line\n"
                 "   05_denormals            - subnormals and FTZ/DAZ\n"
                 "   06_div_to_mul           - division -> reciprocal multiply\n"
                 "   07_dist_squared         - sqrt vs DistSquared\n"
                 "   08_schlemiel_strlen     - invariant (strlen) inside a loop\n"
                 "   09_int_div_pow2         - div/mod by a power of two\n"
                 "   10_soa_vs_aos           - SoA instead of AoS\n"
                 "   11_alloc_in_hot_loop    - allocation in a hot loop\n"
                 "   12_vector_reserve       - vector without reserve\n"
                 "   13_branchless           - branchless via cmov\n"
                 "   14_endl_vs_newline      - std::endl vs '\\n'\n"
                 "   15_pow_vs_mul           - pow(x,2) vs x*x\n\n"
                 "Example (CMake): cmake --build build --target 02_cache_locality\n"
                 "Then run the matching .exe from the build directory.\n";
    return 0;
}
