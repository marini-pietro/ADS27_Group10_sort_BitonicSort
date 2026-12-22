#define main demo_main
#include "bitonic_sort.cpp"
#undef main

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <numeric>
#include <random>

int main() {
    using clock = std::chrono::steady_clock;
    std::puts("input,n,bitonic_ns,std_sort_ns,comparisons,swaps");
    for (const char* kind : {"random", "sorted", "reversed", "equal"}) {
        for (int k = 4; k <= 22; ++k) {
            const std::size_t n = std::size_t{1} << k;
            bitonic_sort::SortBuffer src(n), work(n);
            std::mt19937 rng(12345);
            std::iota(src.begin(), src.end(), 0);
            if (!std::strcmp(kind, "random")) std::shuffle(src.begin(), src.end(), rng);
            if (!std::strcmp(kind, "reversed")) std::reverse(src.begin(), src.end());
            if (!std::strcmp(kind, "equal")) std::fill(src.begin(), src.end(), 7);

            // Small n: repeat until about 2^16 elements are sorted per sample.
            const std::size_t batch = std::max<std::size_t>(1, (std::size_t{1} << 16) / n);
            heritage::SortMetrics m;
            auto median = [&](auto sorter) {
                std::array<double, 11> t{};
                for (double& x : t) {
                    double total = 0;
                    for (std::size_t b = 0; b < batch; ++b) {
                        // Fresh permutation every time, or the branch predictor memorises small inputs.
                        if (!std::strcmp(kind, "random")) std::shuffle(src.begin(), src.end(), rng);
                        std::copy(src.begin(), src.end(), work.begin());   // not timed
                        const auto a = clock::now();
                        sorter();
                        total += std::chrono::duration<double, std::nano>(clock::now() - a).count();
                    }
                    x = total / static_cast<double>(batch);
                }
                std::ranges::sort(t);
                return t[t.size() / 2];
            };
            const double bit = median([&] { bitonic_sort::sort(work, m, bitonic_sort::ASCENDING); });
            const double ref = median([&] { std::sort(work.begin(), work.end()); });
            std::printf("%s,%zu,%.1f,%.1f,%zu,%zu\n", kind, n, bit, ref, m.comparisons, m.element_swaps);
            std::fflush(stdout);
        }
    }
}
