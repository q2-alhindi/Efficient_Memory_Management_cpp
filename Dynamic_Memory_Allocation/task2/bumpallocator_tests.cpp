#include "bumpallocator.hpp" // Include the BumpAllocator implementation
#include "simpletest/simpletest.h"      // Include the SimpleTest framework

// Define test groups
char const *groups[] = {
    "BumpAllocator",
};

// Test 1: Basic Allocation
DEFINE_TEST_G(BumpTest1, BumpAllocator) {
    BumpAllocator bumper(20 * sizeof(int)); // Create a bump allocator with limited space

    int *x = bumper.alloc<int>(10); // Allocate memory for 10 integers
    TEST_MESSAGE(x != nullptr, "Failed to allocate memory!");

    int *y = bumper.alloc<int>(10); // Allocate memory for another 10 integers
    TEST_MESSAGE(y != nullptr, "Failed to allocate memory!");
}
// Test 2: Testing different data types
DEFINE_TEST_G(Bumptest2, BumpAllocator) {
    BumpAllocator allocator(64);

    int* intPtr = allocator.alloc<int>(1); //allocating an integer
    TEST_MESSAGE(intPtr != nullptr, "Failed to allocate memory for an int!");

    double* doublePtr = allocator.alloc<double>(1); //allocating a double
    TEST_MESSAGE(doublePtr != nullptr, "Failed to allocate memory for a double!");

    char* charPtr = allocator.alloc<char>(1); //allocating a char
    TEST_MESSAGE(charPtr != nullptr, "Failed to allocate memory for a char!");

    float* floatptr = allocator.alloc<float>(1); //allocating a float
    TEST_MESSAGE(charPtr != nullptr, "Failed to allocate memory for a float!");

}


// Test 3: Exceed Memory Limit
DEFINE_TEST_G(Bumptest3, BumpAllocator) {
    BumpAllocator allocator(64); // Small allocator for testing limits

    int *x = allocator.alloc<int>(10); // Should succeed
    TEST_MESSAGE(x != nullptr, "Failed to allocate memory within bounds!");

    int *y = allocator.alloc<int>(20); // Should fail due to insufficient space
    TEST_MESSAGE(y == nullptr, "Allocation succeeded when it should have failed!");
}

// Test 4: Deallocation and Reset
DEFINE_TEST_G(Bumptest4, BumpAllocator) {
    BumpAllocator allocator(128); // Initialize allocator with 128 bytes

    // Allocate memory to exhaust the allocator
    int *x = allocator.alloc<int>(30); // Allocate 30 integers (120 bytes)
    TEST_MESSAGE(x != nullptr, "Failed to allocate memory for 30 integers!");

    // Try allocating more memory, which should fail
    int *y = allocator.alloc<int>(10); // Should fail due to insufficient space
    TEST_MESSAGE(y == nullptr, "Allocator should fail when memory is exhausted!");

    // Deallocate memory and reset the allocator
    allocator.dealloc(); 
    // Try allocating again after reset, which should succeed
    int *z = allocator.alloc<int>(30); // Allocate 30 integers again
    TEST_MESSAGE(z != nullptr, "Allocator did not reset properly after deallocation!");
}


// Main function to run tests
int main() {
    bool pass = true;
    for (auto group : groups) {
        pass &= TestFixture::ExecuteTestGroup(group, TestFixture::Verbose);
    }
    return pass ? 0 : 1;
}
