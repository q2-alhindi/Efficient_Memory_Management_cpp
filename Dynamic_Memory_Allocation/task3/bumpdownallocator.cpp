#include "bumpdownallocator.hpp"

// Constructor - Allocates memory for the bump allocator
BumpAllocator::BumpAllocator(std::size_t size)
    : capacity(size), used(0), allocCount(0) {
    heap = new char[size];          // Allocate memory block
    next = heap + size;             // Set `next` to the end of the memory block
}

// Destructor - Frees the allocated memory chunk
BumpAllocator::~BumpAllocator() {
    delete[] heap;
}

// Deallocates all allocations if allocation count reaches zero
void BumpAllocator::dealloc() {
    if (allocCount > 0) {
        --allocCount; // Decrement allocation counter
    }

    // Reset memory if all allocations are freed
    if (allocCount == 0) {
        next = heap + capacity; // Reset bump pointer to the end of the heap
        used = 0;               // Reset memory usage
    }
}

// Utility function to print allocator status
void BumpAllocator::printStatus() const {
    std::cout << "Memory used: " << used << " / " << capacity << " bytes\n";
    std::cout << "Allocations: " << allocCount << "\n";
}
