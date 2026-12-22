// sort's file has its own main(); we rename it so it can be included unchanged.
#define main demo_main
#include "bitonic_sort.cpp"
#undef main

#include <algorithm>
#include <bit>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <numeric>
#include <random>
#include <vector>  

static std::size_t checks = 0;
static void require(bool ok, const char* what) {
    ++checks;
    if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); std::exit(1); }
}

// this should give n/4 * k(k+1) comparators for n = 2^k, independent of the data.
static std::size_t expected_comparisons(std::size_t n) {
    if (n < 2) return 0;
    const std::size_t k = std::bit_width(n) - 1;
    return n * k * (k + 1) / 4;
}

static void check(const std::vector<int>& in) {
    for (int dir : {bitonic_sort::ASCENDING, bitonic_sort::DESCENDING}) {
        bitonic_sort::SortBuffer buf(in.size());
        std::ranges::copy(in, buf.begin());
        heritage::SortMetrics m;
        bitonic_sort::sort(buf, m, dir);

        std::vector<int> want = in;   // oracle: std::sort
        if (dir == bitonic_sort::ASCENDING) std::ranges::sort(want);
        else std::ranges::sort(want, std::greater<>{});

        require(std::equal(want.begin(), want.end(), buf.begin(), buf.end()), "output matches std::sort");
        require(m.comparisons == expected_comparisons(in.size()), "comparison count matches formula");
        require(m.element_swaps <= m.comparisons, "swaps <= comparisons");
    }
}

int main() {
    // hand-written cases ig
    check({});
    check({42});
    check({2, 1});
    check({INT_MAX, INT_MIN, 0, -1});
    check({5, 5, 5, 5, 5, 5, 5, 5});
    check({1, 2, 3, 4, 5, 6, 7, 8});
    check({8, 7, 6, 5, 4, 3, 2, 1});

    // All 0/1 inputs: by the 0-1 principle this proves the network correct for n <= 16
    for (std::size_t n : {2u, 4u, 8u, 16u})
        for (unsigned long mask = 0; mask < (1ul << n); ++mask) {
            std::vector<int> v(n);
            for (std::size_t i = 0; i < n; ++i) v[i] = (mask >> i) & 1;
            check(v);
        }

    // All permutations of 8 distinct keys
    std::vector<int> p(8);
    std::iota(p.begin(), p.end(), 0);
    do check(p); while (std::ranges::next_permutation(p).found);

    // Random inputs, fixed seed: full range and many duplicates
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> wide(INT_MIN, INT_MAX), narrow(0, 3);
    for (int k = 0; k <= 12; ++k)
        for (int t = 0; t < 200; ++t) {
            std::vector<int> v(std::size_t{1} << k);
            for (int& x : v) x = (t % 2) ? wide(rng) : narrow(rng);
            check(v);
        }

    // Documented limitation: non-power-of-two sizes are rejected, data untouched
    for (std::size_t n : {3u, 5u, 6u, 7u, 100u, 1023u}) {
        bitonic_sort::SortBuffer buf(n);
        std::iota(buf.begin(), buf.end(), 0);
        heritage::SortMetrics m;
        bool threw = false;
        try { bitonic_sort::sort(buf, m, bitonic_sort::ASCENDING); }
        catch (const std::invalid_argument&) { threw = true; }
        require(threw && std::is_sorted(buf.begin(), buf.end()), "rejects non-power-of-two");
    }

    // Invalid direction
    bitonic_sort::SortBuffer buf(4);
    std::iota(buf.begin(), buf.end(), 0);
    heritage::SortMetrics m;
    bool threw = false;
    try { bitonic_sort::sort(buf, m, 7); }
    catch (const std::invalid_argument&) { threw = true; }
    require(threw, "rejects invalid direction");

    std::printf("All %zu checks passed.\n", checks);
}
