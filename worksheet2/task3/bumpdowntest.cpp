#include "bumpdownallocator.hpp"
#include "benchmark.hpp"
#include <iostream>

// Benchmark functions
void smallAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        allocator.alloc<int>(); // Single integer allocation
    }
}

void largeAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        allocator.alloc<double>(100); // Array of 100 doubles
    }
}

void mixedAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        if (i % 2 == 0)
            allocator.alloc<int>(); // Single integer
        else
            allocator.alloc<double>(10); // Array of 10 doubles
    }
}

int main() {
    constexpr size_t memorySize = 1024 * 1024; // 1 MB
    BumpAllocator downwardAllocator(memorySize); // Create downward bump allocator

    std::cout << "Benchmarking Downward Bump Allocator:\n";

    // Benchmark small allocations
    Benchmark::measure("Small Allocations", smallAllocations, downwardAllocator, 10);

    // Benchmark large allocations
    Benchmark::measure("Large Allocations", largeAllocations, downwardAllocator, 10);

    // Benchmark mixed allocations
    Benchmark::measure("Mixed Allocations", mixedAllocations, downwardAllocator, 10);

    return 0;
}
