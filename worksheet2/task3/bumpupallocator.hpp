// BumpAllocator.hpp
#ifndef BUMP_ALLOCATOR_HPP
#define BUMP_ALLOCATOR_HPP

#include <cstddef> // for std::size_t
#include <iostream>

class BumpAllocator {
private:
    char* heap;          // Starting address of the allocated memory chunk
    char* next;          // Pointer to the next free memory location within the chunk
    std::size_t capacity; // Total size of the allocated memory
    std::size_t used;     // Total memory used
    int allocCount;       // Tracks the number of allocations

public:
    // Constructor - Allocates memory for the bump allocator
    explicit BumpAllocator(std::size_t size);

    // Destructor - Frees the allocated memory chunk
    ~BumpAllocator();

    // Template function to allocate space for N objects of type T
    template<typename T>
    T* alloc(std::size_t numObjects = 1) {
        std::size_t requiredSize = sizeof(T) * numObjects;

        // Check if enough space remains in the memory chunk
        if (used + requiredSize > capacity) {
            std::cerr << "Out of memory!\n";
            return nullptr; // Not enough memory
        }

        T* allocatedMemory = reinterpret_cast<T*>(next); // Allocate memory
        next += requiredSize; // Move bump pointer forward
        used += requiredSize; // Track memory usage
        ++allocCount; // Increment allocation counter

        return allocatedMemory; // Return pointer to allocated memory
    }

    // Deallocates all allocations if allocation count reaches zero
    void dealloc();

    // Utility function to print allocator status
    void printStatus() const;
};

#endif // BUMP_ALLOCATOR_HPP
