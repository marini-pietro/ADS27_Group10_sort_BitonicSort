#define main demo_main // Redefine this main to demo_main to avoid conflicts with the main function in bitonic_sort.cpp
#include "../bitonic_sort.cpp" // Textually include the implementation of bitonic_sort.cpp to access its functions and classes for benchmarking
#undef main // Undefine the main macro to restore the original main function definition for this file
// This will result in a translation unit with two main functions 
// This solution is fragile but works for this simple benchmark so there is no need to complicate the codebase. Be sure to compile this file separately from bitonic_sort.cpp to avoid multiple definition errors.

#include <algorithm> // For std::sort, std::shuffle, std::reverse, std::fill
#include <array> // For std::array
#include <chrono> // For std::chrono::steady_clock and duration calculations
#include <cstdio> // For std::puts and std::printf
#include <cstring> // For std::strcmp
#include <numeric> // For std::iota
#include <random> // For std::mt19937 and random number generation

int main() {

    // Define a type alias for the steady clock from the chrono library to measure elapsed time accurately.
    using clock = std::chrono::steady_clock;

    // Print the head for the CSV output
    std::puts("input,n,bitonic_ns,std_sort_ns,comparisons,swaps");

    // Loop over different kinds of input arrays: random, sorted, reversed, and equal.
    for (const char* kind : {"random", "sorted", "reversed", "equal"}) {

        // Loop over different sizes of input arrays, from 2^4 to 2^22 elements.
        for (int k = 4; k <= 22; ++k) {

            // Define a constant for the size of the input array.
            // Calculated as 1 shifted left by k, which is equivalent to 2 raised to the power of k.
            const std::size_t INPUT_SIZE = std::size_t{1} << k;

            // Create the source and work buffers with the specified input size.
            bitonic_sort::SortBuffer src(INPUT_SIZE), work(INPUT_SIZE);

            // Initialize a random number generator with a fixed seed for reproducibility.
            // Using std::mt19937, a Mersenne Twister engine.
            std::mt19937 rng(12345);

            // Fill the source buffer with sequential integers starting from 0.
            std::iota(src.begin(), src.end(), 0);

            // Shuffle, reverse, or fill the source buffer based on the specified kind of input.
            if (!std::strcmp(kind, "random")) std::shuffle(src.begin(), src.end(), rng); // Shuffle the elements in the source buffer randomly for the "random" case.
            if (!std::strcmp(kind, "reversed")) std::reverse(src.begin(), src.end()); // Reverse the order of elements in the source buffer for the "reversed" case.
            if (!std::strcmp(kind, "equal")) std::fill(src.begin(), src.end(), 7); // Fill the buffer with the same arbitrary value (7 in this case) for the "equal" case.

            // Small INPUT_SIZE: repeat until about 2^16 elements are sorted per sample.
            const std::size_t batch = std::max<std::size_t>(1, (std::size_t{1} << 16) / INPUT_SIZE);

            // Measure the performance of the bitonic sort and std::sort.
            heritage::SortMetrics metrics;
            auto median = [&](auto sorter) { // Lambda function to measure the median execution time of a sorting function.
                std::array<double, 11> t{}; // Array to hold timing measurements for 11 samples.
                for (double& x : t) {
                    double total = 0; // Variable to accumulate the total execution time for the current sample.

                    // Loop to perform multiple sorting operations for the current sample to get a more accurate measurement.
                    for (std::size_t b = 0; b < batch; ++b) {
                        // Fresh permutation every time, or the branch predictor memorises small inputs.
                        if (!std::strcmp(kind, "random")) std::shuffle(src.begin(), src.end(), rng);

                        // Copy the source buffer to the work buffer.
                        std::copy(src.begin(), src.end(), work.begin());
                        const auto a = clock::now(); // Start timing before calling the sorter function. auto keyword allows the compiler to deduce the type of a based on the return type of clock::now().
                        sorter(); // Call the sorter function passed as an argument to measure its execution time.
                        total += std::chrono::duration<double, std::nano>(clock::now() - a).count(); // Calculate the elapsed time in nanoseconds by subtracting the start time from the current time, converting it to a duration in nanoseconds, and adding it to the total time for this batch.
                    }

                    x = total / static_cast<double>(batch); // Calculate the average time for this sample and store it in x.
                    // Since the loop is defined as double& x : t, x is a reference to each element in the array t, allowing direct modification of the array elements.
                }

                // Sort the timing measurements to find the median value.
                std::ranges::sort(t);

                // Return the median value from the sorted array of timing measurements.
                return t[t.size() / 2];
            };

            // Measure the median execution time for bitonic sort and std::sort, and print the results in CSV format.
            const double bit = median([&] {bitonic_sort::sort(work, metrics, bitonic_sort::ASCENDING);});
            const double ref = median([&] {std::sort(work.begin(), work.end());});

            // Print the results in CSV format: input type, size, bitonic sort time, std::sort time, number of comparisons, and number of swaps.
            std::printf("%s,%zu,%.1f,%.1f,%zu,%zu\n", kind, INPUT_SIZE, bit, ref, metrics.comparisons, metrics.element_swaps);
            std::fflush(stdout); // Flush the output buffer to ensure that the printed results are immediately visible in the console or redirected output.
        }
    }
}
