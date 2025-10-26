// BumpAllocator.hpp
#ifndef BUMP_ALLOCATOR_HPP
#define BUMP_ALLOCATOR_HPP

#include <cstddef> // for std::size_t
#include <iostream>

class BumpAllocator {
public:
    char* heap;          // Starting address of the allocated memory chunk
    char* next;          // Pointer to the next free memory location within the chunk
    std::size_t capacity; // Total size of the allocated memory
    std::size_t used;     // Total memory used
    int allocCount;       // Tracks the number of allocations
    
public:
    explicit BumpAllocator(std::size_t size);
    ~BumpAllocator();

    template<typename T>
    T* alloc(std::size_t numObjects = 1) {
        std::size_t requiredSize = sizeof(T) * numObjects;

        // Alignment logic (if needed)
        std::size_t alignment = alignof(T);
        std::size_t padding = (reinterpret_cast<std::uintptr_t>(next) - requiredSize) % alignment;
        if (padding != 0) {
            padding = alignment - padding;
        }

        // Check for available space
        if (next - requiredSize - padding < heap) {
            std::cerr << "Out of memory!\n";
            return nullptr;
        }

        next -= (requiredSize + padding);
        T* allocatedMemory = reinterpret_cast<T*>(next);
        used += (requiredSize + padding);
        ++allocCount;

        return allocatedMemory;
    }


    // Deallocates all allocations if allocation count reaches zero
    void dealloc();

    // Utility function to print allocator status
    void printStatus() const;
};

#endif // BUMP_ALLOCATOR_HPP
