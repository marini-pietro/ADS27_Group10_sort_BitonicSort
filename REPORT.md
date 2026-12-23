History

Our report starts from Batcher's 1968 paper, introducing sorting networks, the comparison element, the odd-even merging network and the recursive construction of the bitonic sorter. It also attempts to place the work in context, covering the key terminology, earlier and later networks, and Batcher's motivation at Goodyear Aerospace: building parallel switching hardware, which shaped choices such as bit-serial input and power-of-two sizes.

Reconstruction

The algorithm was rebuilt as recursive pseudocode and then implemented in C++20. This meant deciding how to serialize the parallel comparators and how to handle non-power-of-two inputs, while acknowledging that the sort is unstable. The resulting program sorts in place in either direction, counts comparisons and swaps, and rejects unsupported sizes and directions.

Evaluation

The theoretical analysis shows that sorting n = 2^k elements takes (n/4)·k(k+1) comparisons, whatever the data. Correctness was tested with exhaustive 0/1 inputs up to n = 16, all permutations of eight keys, random inputs up to 4096 elements and several edge cases. Benchmarks then compared the implementation with std::sort on four input types, from 2^4 to 2^22 elements. The measured comparison counts match the formula, but at the largest size bitonic sort is about 4.6 times slower on random data and 12 to 28 times slower on structured data. Our report discusses branch prediction, cache locality and small-input overhead as explanations for its timing behaviour.

Legacy

Although bitonic sort is rarely used on its own on sequential CPUs, its fixed and highly parallel pattern of comparisons keeps it relevant. The report highlights its use on GPUs, in FPGA and ASIC circuits, and in privacy-preserving computation, where the order of operations should not reveal anything about the data.