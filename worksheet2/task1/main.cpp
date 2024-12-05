// main.cpp
#include "bumpallocator.hpp"
#include <iostream>

int main() {
    // Create an allocator with a memory size of 1024 bytes
    BumpAllocator allocator(1024);

    // Allocate memory for a single int
    int* intPtr = allocator.alloc<int>();
    if (intPtr) {
        *intPtr = 42;
        std::cout << "Allocated int: " << *intPtr << "\n";
    }

    // Allocate memory for an array of 20 doubles
    double* doubleArray = allocator.alloc<double>(20);
    if (doubleArray) {
        for (int i = 0; i < 20; ++i) {
            doubleArray[i] = static_cast<double>(i) * 1.5;
            std::cout << "doubleArray[" << i << "] = " << doubleArray[i] << "\n";
        }
    }

    allocator.printStatus(); // Show status of allocations

    // Attempt to allocate more than remaining memory to force failure
    char* largeAlloc = allocator.alloc<char>(2000);
    if (!largeAlloc) {
        std::cout << "Allocation failed as expected when out of memory.\n";
    }

    // Deallocate all allocations (decrement count to zero and reset memory)
    allocator.dealloc(); 
    allocator.dealloc(); // Ensure all allocations are freed
    allocator.printStatus(); // Check that the allocator reset

    // Allocate memory again after reset to verify functionality
    int* newIntPtr = allocator.alloc<int>();
    if (newIntPtr) {
        *newIntPtr = 100;
        std::cout << "Allocated int after reset: " << *newIntPtr << "\n";
    }
    allocator.printStatus();

    return 0;
}
