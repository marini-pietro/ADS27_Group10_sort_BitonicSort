#define main demo_main // Redefine this main to demo_main to avoid conflicts with the main function in bitonic_sort.cpp
#include "../bitonic_sort.cpp" // Textually include the implementation of bitonic_sort.cpp to access its functions and classes for benchmarking
#undef main // Undefine the main macro to restore the original main function definition for this file
// This will result in a translation unit with two main functions 
// This solution is fragile but works for these simple tests so there is no need to complicate the codebase. Be sure to compile this file separately from bitonic_sort.cpp to avoid multiple definition errors.

#include <algorithm> // For std::sort, std::shuffle, std::reverse, std::fill
#include <bit> // For std::bit_width
#include <climits> // For INT_MIN and INT_MAX
#include <cstdio> // For std::puts and std::printf
#include <cstdlib> // For std::exit
#include <functional> // For std::greater
#include <numeric> // For std::iota
#include <random> // For std::mt19937 (Mersenne Twister RNG engine) and random number generation
#include <vector>  // For std::vector

static std::size_t checks = 0; // Counter for the number of checks performed

// Helper function to assert a condition and print an error message if it fails
static void require(bool ok, const char* what) {
    ++checks;

    // If the condition is not met, print an error message and exit the program with a failure status
    if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); std::exit(1); }
}

// Calculate the expected number of comparisons for a bitonic sort of size n, where n is a power of two. The formula is derived from the structure of the bitonic sorting network.
// The result should be n/4 * k(k+1) comparators for n = 2^k, independent of the data.
static std::size_t expected_comparisons(std::size_t n) {
    if (n < 2) return 0; // No comparisons needed for empty or single-element arrays

    // Note: no need to check if n is a power of two here, as the function is only called with valid inputs or purposefully wrong inputs in the test suite.
    // Checking for power-of-two is done in the implementation we are testing, checking in this function would be redudant and would stop the tests with purposefully wrong inputs. 

    const std::size_t k = std::bit_width(n) - 1; // Calculate k such that n = 2^k.
    // Since n is in the form 2^k, its binary representation has exactly one bit set. std::bit_width returns the number of bits needed to represent n and subtracting 1 from it gives us k.
    // For example, if n = 16 (which is 2^4), std::bit_width(16) returns 5, and k = 5 - 1 = 4.

    return (n * k * (k + 1)) / 4;
    // Bring everything under the denominator 4 to avoid incorrect implicit floor/ceil application.
    // For k = 1, n = 2, the C++ formula: (n / 4) * k * (k + 1) would incorrectly evaluate n/4 as 0 due to integer division, resulting in 0 comparisons instead of the correct 1 comparison.
}

// Check the correctness of the bitonic sort implementation for a given input vector.
// This function tests both ascending and descending sorting directions, compares the output with std::sort, and verifies that the number of comparisons matches the expected formula.
static void check(const std::vector<int>& in) {

    // Loop over both sorting directions: ASCENDING and DESCENDING
    for (int dir : {bitonic_sort::ASCENDING, bitonic_sort::DESCENDING}) {
        
        // Create a SortBuffer of the same size as the input vector and copy the input data into it
        bitonic_sort::SortBuffer buf(in.size());
        std::ranges::copy(in, buf.begin());

        // Create a SortMetrics object to track the sorting metrics during the sort operation
        heritage::SortMetrics metrics;

        // Call the bitonic sort function with the buffer, metrics, and sorting direction
        bitonic_sort::sort(buf, metrics, dir);

        // Create a copy of the input vector to serve as the expected output using std::sort
        std::vector<int> want = in;  // oracle: std::sort

        // Sort the expected output vector using std::sort in the specified direction
        if (dir == bitonic_sort::ASCENDING) std::sort(want.begin(), want.end());
        else std::sort(want.begin(), want.end(), std::greater<>{});

        // Check that the output from the bitonic sort matches the expected output from std::sort
        require(std::equal(want.begin(), want.end(), buf.begin(), buf.end()), "output matching oracle std::sort");

        // Check that the number of comparisons made during the sort matches the expected number based on the formula for bitonic sort
        require(metrics.comparisons == expected_comparisons(in.size()), "comparison count matching formula");

        // Check that the number of element swaps does not exceed the number of comparisons, as each swap requires at least one comparison
        require(metrics.element_swaps <= metrics.comparisons, "swaps <= comparisons");
    }
}

int main() {
    // Trivial and minimal inputs
    check({});
    check({42});
    check({2, 1});

    // Integer boundaries, including both possible orders and repeated extrema
    check({INT_MIN, INT_MAX});
    check({INT_MAX, INT_MIN, 0, -1});
    check({INT_MAX, INT_MIN, 0, INT_MAX, -1, INT_MIN, 1, 0});

    // Duplicate-heavy inputs
    check({7, 7, 7, 7});
    check({5, 5, 5, 5, 5, 5, 5, 5});
    check({4, -1, 4, 0, -1, 4, 0, -1});

    // Ordered and structured inputs
    check({1, 2, 3, 4, 5, 6, 7, 8});
    check({8, 7, 6, 5, 4, 3, 2, 1});
    check({9, 10, 11, 12, 1, 2, 3, 4});
    check({1, 3, 5, 7, 2, 4, 6, 8});
    check({16, 1, 15, 2, 14, 3, 13, 4, 12, 5, 11, 6, 10, 7, 9, 8});

    // All 0/1 inputs: by the 0-1 principle this proves the network correct for n <= 16
    for (std::size_t n : {2u, 4u, 8u, 16u})
        for (unsigned long mask = 0; mask < (1ul << n); ++mask) {
            std::vector<int> v(n);
            for (std::size_t i = 0; i < n; ++i) v[i] = (mask >> i) & 1;
            check(v);
        }

    // All permutations of 8 distinct keys
    std::vector<int> perms(8);
    std::iota(perms.begin(), perms.end(), 0);
    do check(perms); while (std::ranges::next_permutation(perms).found);

    // Random inputs, fixed seed: full range and many duplicates
    std::mt19937 rng(12345); // Mersenne Twister RNG engine seeded with a fixed value for reproducibility
    std::uniform_int_distribution<int> wide(INT_MIN, INT_MAX), narrow(0, 3); // Two distributions: wide for full integer range, narrow to create many duplicates
    // Test various sizes from 1 to 2^12 (4096) and repeat each size 200 times with different random inputs
    for (int k = 0; k <= 12; ++k) {
        for (int t = 0; t < 200; ++t) {
            std::vector<int> v(std::size_t{1} << k); // Create a vector of size 2^k
            for (int& x : v) x = (t % 2) ? wide(rng) : narrow(rng); // Fill the vector with random values, alternating between wide and narrow distributions for variety
            check(v); // Check the correctness of the bitonic sort implementation for the generated random input
        }
    }

    // Documented limitation: non-power-of-two sizes are rejected, data will remain untouched
    for (std::size_t n : {3u, 5u, 6u, 7u, 100u, 1023u}) { // Test various non-power-of-two sizes, u indicates unsigned integers
        bitonic_sort::SortBuffer buf(n); // Create a SortBuffer of size n
        std::iota(buf.begin(), buf.end(), 0); // Fill the buffer with sequential values starting from 0
        heritage::SortMetrics metrics; // Create a SortMetrics object to track the sorting metrics
        bool threw = false; // Flag to indicate whether an exception was thrown
        try { bitonic_sort::sort(buf, metrics, bitonic_sort::ASCENDING); } // Attempt to sort the buffer with an invalid size (non-power-of-two)
        catch (const std::invalid_argument&) { threw = true; } // Catch the expected std::invalid_argument exception and set the threw flag to true
        require(threw && std::is_sorted(buf.begin(), buf.end()), "Rejection of invalid input size (non-power-of-two)");
    }

    // Test the rejection of an invalid sorting direction
    bitonic_sort::SortBuffer buf(4); // Create a SortBuffer of size 4
    std::iota(buf.begin(), buf.end(), 0); // Fill the buffer with sequential values starting from 0
    heritage::SortMetrics metrics; // Create a SortMetrics object to track the sorting metrics
    bool threw = false; // Flag to indicate whether an exception was thrown
    try { bitonic_sort::sort(buf, metrics, 7); } // Attempt to sort the buffer with an invalid direction (7 is arbitrary and not a valid sorting direction)
    catch (const std::invalid_argument&) { threw = true; } // Catch the expected std::invalid_argument exception and set the threw flag to true
    require(threw, "Rejection of invalid direction"); // Verify that the exception was thrown as expected for the invalid sorting direction

    std::printf("All %zu checks passed.\n", checks);
}
