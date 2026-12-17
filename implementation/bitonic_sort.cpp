#include "metrics.hpp" // Include the metrics header file for tracking sorting metrics
#include <cstddef> // Include the cstddef header to access std::size_t
#include <iostream> // Include iostream for printing the result
#include <stdexcept> // Include stdexcept for reporting invalid input sizes
#include <utility> // Include utility for std::swap

// Begin the bitonic_sort namespace to encapsulate the sorting logic and avoid name collisions
namespace bitonic_sort {

// Constants to represent sorting directions.
constexpr int ASCENDING = 1;
constexpr int DESCENDING = 0;

// The SortBuffer class encapsulates a dynamically allocated buffer for sorting operations.
class SortBuffer {

// public interface for the SortBuffer class
public:
    // Constructor to allocate a buffer of the specified size
    // explicit specifier prevents implicit conversions, ensuring that the constructor is only called with a size argument.
    explicit SortBuffer(std::size_t size)
        : data_(new int[size]), size_(size) {}

    // Destructor to deallocate the buffer
    ~SortBuffer() {
        delete[] data_;
    }

    // Delete the copy constructor and assignment operator to prevent shallow copies
    // Without dedicated deep copy logic C++ would copy only the pointer, so both objects would try to delete the same memory when destroyed, leading to undefined behavior.
    SortBuffer(const SortBuffer&) = delete;
    SortBuffer& operator=(const SortBuffer&) = delete;
    // TODO: Understand if logic for deep copies is necessary or we can skip it

    // Getter method to get the beginning of the buffer
    // noexcept specifier indicates that this function is not supposed to throw exceptions
    // if it does std::terminate is called immediately
    int* begin() noexcept {
        return data_;
    }

    // Getter method to get the end of the buffer
    // noexcept specifier indicates that this function is not supposed to throw exceptions
    // if it does std::terminate is called immediately
    int* end() noexcept {
        return data_ + size_;
    }

// private members of the SortBuffer class
private:
    int* data_; // Pointer to the dynamically allocated buffer
    std::size_t size_; // Number of elements stored in the buffer
};

// Anonymous namespace to encapsulate helper functions, only sort(), SortBuffer and the constants are visible outside.
// Not strictly necessary but useful to avoid polluting the global namespace with implementation details and reducing potential namespace collisions.
namespace {

    void compAndSwap(int a[], std::size_t i, std::size_t j, int dir,
                     heritage::SortMetrics& metrics) {

        // Count the function call (comparison between the two elements) in the metrics
        ++metrics.comparisons;

        // In ascending order, the smaller value must come first.
        // In descending order, the larger value must come first.
        const bool outOfOrderAscending = (dir == ASCENDING) && (a[i] > a[j]);
        const bool outOfOrderDescending = (dir == DESCENDING) && (a[i] < a[j]);

        if (outOfOrderAscending || outOfOrderDescending) {
            std::swap(a[i], a[j]);

            // Count the swap operation in the metrics only when a swap occurs
            ++metrics.element_swaps;
        }
    }

    /*It recursively sorts a bitonic sequence in ascending order,
    if dir = ASCENDING, and in descending order otherwise (dir = DESCENDING).
    The sequence to be sorted starts at index position low, and cnt is the
    number of elements in that sequence.

    The metrics reference is passed through each recursive call so that all
    comparisons and swaps contribute to the same counters.*/
    void bitonicMerge(int a[], std::size_t low, std::size_t cnt, int dir,
                      heritage::SortMetrics& metrics) {
        if (cnt > 1) {
            // Compare elements in the first half with their corresponding
            // elements in the second half, moving out-of-order values apart.
            const std::size_t k = cnt / 2;

            for (std::size_t i = low; i < low + k; ++i) {
                compAndSwap(a, i, i + k, dir, metrics);
            }

            // Recursively merge each half. Both halves are now bitonic
            // subsequences in the same requested direction.
            bitonicMerge(a, low, k, dir, metrics);
            bitonicMerge(a, low + k, k, dir, metrics);
        }
    }

    // Sort a sequence by recursively splitting it into two halves, sorting each half in opposite directions
    // to produce a bitonic sequence and then merging the two halves into a single sorted sequence.
    //
    // a: The array to be sorted.
    // low: The starting index of the sequence to be sorted.
    // cnt: The number of elements in the sequence to be sorted.
    // dir: The direction of sorting (ASCENDING or DESCENDING).
    // metrics: A reference to a SortMetrics object that tracks the number of comparisons and swaps
    void bitonicSort(int a[], std::size_t low, std::size_t cnt, int dir,
                     heritage::SortMetrics& metrics) {
        
        // If the sequence has more than one element, divide cnt by 2 to find the midpoint, 
        // recursively sort the two halves in opposite directions, and then merge them
        // in the direction specified by dir. If the sequence has one or zero elements, it is already sorted.
        if (cnt > 1) {
            const std::size_t k = cnt / 2;

            // Sort the first half in ascending order.
            bitonicSort(a, low, k, ASCENDING, metrics);

            // Sort the second half in descending order.
            // The two oppositely sorted halves together form a bitonic sequence.
            bitonicSort(a, low + k, k, DESCENDING, metrics);

            // Merge the whole sequence in the direction specified by the caller.
            bitonicMerge(a, low, cnt, dir, metrics);
        }
    }

    // Bitonic Sort's recursive splitting and merging assumes that every
    // subsequence can be divided into two equal halves. Therefore, the number
    // of elements must be a power of two (except for trivially base cases).
    //
    // noexcept specifier indicates that this function is not supposed to throw exceptions
    // if it does std::terminate is called immediately
    //
    // Check if a given value is a power of two. Returns true if it is, false otherwise.
    // If a value is a power of two then its binary representation will have exactly one bit set to 1.
    // Therefore, if the value is a power of two, the logical AND of value and (value - 1) will be zero. 
    // This is because (value - 1) will have all bits after the position of the single bit set to 1 (in value) set to 0 
    // For example, 16 (10000 in binary) & 15 (01111 in binary) is 0.
    bool isPowerOfTwo(std::size_t value) noexcept {
        return value != 0 && (value & (value - 1)) == 0;
    }

} // End of the anonymous namespace containing implementation details

void sort(SortBuffer& buffer, heritage::SortMetrics& metrics, int dir) {
    // Start each invocation with clean counters. ScopedTimer adds the elapsed
    // duration to metrics.elapsed_us when it goes out of scope, including when
    // validation throws an exception.
    metrics.reset();
    heritage::ScopedTimer timer(metrics.elapsed_us);

    // Obtain the buffer's data range using its public begin() and end() methods.
    int* const data = buffer.begin();
    const std::size_t size = static_cast<std::size_t>(buffer.end() - data);

    // An empty buffer or a buffer with one element is already sorted.
    if (size <= 1) {
        return;
    }

    // The standard bitonic sorting network requires a power-of-two length.
    // Explicitly reject unsupported sizes explicitly instead of running the algorithm
    // with invalid split boundaries and potentially producing incorrect output.
    if (!isPowerOfTwo(size)) {
        throw std::invalid_argument(
            "Bitonic sort requires the buffer size to be a power of two.");
    }

    // Validate the sorting direction. Only ASCENDING and DESCENDING are supported.
    if (dir != ASCENDING && dir != DESCENDING) {
        throw std::invalid_argument(
            "Bitonic sort requires the direction to be either ASCENDING or DESCENDING.");
    }

    // Call the recursive bitonic sort function with the buffer's data, starting index 0, size of the buffer, sorting direction, and metrics reference.
    bitonicSort(data, 0, size, dir, metrics);

    // This implementation sorts in place and does not create an auxiliary
    // buffer. Consequently, buffer_moves, alloc_count, and
    // peak_aux_bytes remain zero after metrics.reset(). The recursion uses the
    // call stack, not dynamically allocated scratch-buffer storage, so it is
    // intentionally not included in peak_aux_bytes.
}

} // End of the namespace bitonic_sort

int main() {

    // Define an array of integers to be sorted.
    int a[] = {3, 7, 4, 8, 6, 2, 1, 5}; 

    // Find the length of the array by dividing the total size of the array by the size of one element.
    const std::size_t len = sizeof(a) / sizeof(a[0]); 

    // Create an instance of SortMetrics to track the sorting metrics.
    heritage::SortMetrics metrics;

    // Create a SortBuffer of the same length as the input array to hold the elements during sorting.
    bitonic_sort::SortBuffer buffer(len);

    // Copy the input values into the buffer that the sort function operates on.
    for (std::size_t i = 0; i < len; ++i) {
        buffer.begin()[i] = a[i];
    }

    // Call the sort function to sort the buffer in the specified order, passing the metrics object to track performance.
    bitonic_sort::sort(buffer, metrics, bitonic_sort::ASCENDING);

    // Print the sorted array to the console.
    std::cout << "Sorted array:\n";
    for (std::size_t i = 0; i < len; ++i) {
        std::cout << buffer.begin()[i] << ' ';
    }
    std::cout << '\n';

    // Print the sorting metrics to the console.
    metrics.print();

    return 0;
}
