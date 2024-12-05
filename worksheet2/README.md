# Worksheet 2: Dynamic Memory Allocation

## Table of Contents
- [Overview](#overview)
- [Getting Started](#getting-started)
  - [Essentials](#essentials)
  - [Initisialing the project environment](#initisialing-the-project-environment)
- [File Structure](#file-structure)
- [Tasks](#tasks)
  - [Task 1: Implementing a bump allocator](#task-1-implementing-a-bump-allocator)
  - [Task 2: Unit Tests](#task-2-unit-tests)
  - [Task 3: Benchmarking Bump Allocators](#task-3-benchmarking-bump-allocators)

## Overview
This worksheet covers the concepts of dynamic memory allocation in C++, emphasising the design and implementation of a custom bump allocator that allocates memory sequentially from a fixed-size pool. The process involves three tasks: developing a type-safe allocator, validating its operation with unit tests utilising the SimpleTest framework, and benchmarking its performance across different allocation techniques. The worksheet additionally entails optimising the allocator to "bump downwards" and comparing it with the conventional upward design.

## Getting started
To get a copy of the project up and running on your local machine, follow these instructions.

## Essentials
C++ 17 compatible compiler (e.g g++ or clang++)

## Initisialing the project environment
1. Clone the repository and navigate into the project directory:
```bash
git clone https://gitlab.uwe.ac.uk/q2-alhendi/asp-worskheet1
```
2. Choose directory
```bash
cd worksheet2
```
3. To run Task 1 follow these steps:
```bash
cd task1
g++ main.cpp bumpallocator.cpp -o run
./run
```
To run Task 2 follow these steps:
```bash
cd task2
g++ bumpallocator_tests.cpp bumpallocator.cpp simpletest/simpletest.cpp -o tests
./tests
```
For Task 3 there are 2 different executable files.
To run the bump up allocator follow these steps:
```bash
cd task3
g++ bumpuptest.cpp bumpupallocator.cpp -o bumpuptest
./bumpuptest
```
To run the bump down allocator follow these steps:
```bash
cd task3 
g++ bumpdowntest.cpp bumpdownallocator.cpp -o bumpdowntest
./bumpdowntest
```
## File Structure
The first 2 tasks consist of three files for organization purposes, each serving a specific purpose.

For task 1:

1. **bumpallocator.hpp**
   - **Purpose**: This is the header file that contains the declaration of the `BumpAllocator` class, including its member functions and variables. It provides the interface for managing dynamic memory using the bump allocation strategy.

2. **bumpallocator.cpp**
   - **Purpose**: This implementation file defines the member functions declared in bumpallocator.hpp, providing the functionality for the BumpAllocator class, including its constructor, destructor, and other methods.

3. **main.cpp**
   - **Purpose**: This is the main file that serves as the entry point of the program. It demonstrates the usage of the `BumpAllocator` class by creating instances, allocating memory, and testing its behavior through example use cases.

For task 2:

The structure remains largely the same as in Task 1. However, the main program file has been renamed from main.cpp to bumpallocator_tests.cpp to better reflect its purpose.

**bumpallocator_tests.cpp**
- **Purpose**: This file serves as the test suite for the BumpAllocator. It integrates the SimpleTest library to validate the functionality of the allocator through unit tests.

For Task 3:

The program structure remains the same, but it has been split into two separate implementations: one for the Bump-Up Allocator and another for the Bump-Down Allocator. The only new file introduced is benchmark.hpp, which is shared between both implementations.

**benchmark.hpp**
- **Purpose**: This header file contains utility functions and classes for benchmarking the performance of both the upward and downward bump allocators.

**Hierarchical representation**
```bash
.
├── task1/
│   ├── bumpallocator.hpp 
│   ├── bumpallocator.cpp     
│   └── main.cpp         
│
├── task2/
│   ├── simpletest/ 
|       ├── simpltest.h
|       ├── simpletest.cpp
│   ├── bumpallocator.hpp 
│   ├── bumpallocator.cpp      
│   └── bumpallocator_tests.cpp           
│
├── task3/
│   ├── benchmark.hpp      
│   ├── bumpdownallocator.cpp      
│   ├── bumpdownallocator.hpp
│   ├── bumpdowntest.cpp      
│   ├── bumpupallocator.cpp
│   ├── bumpupallocator.hpp
│   ├── bumpuptest.cpp          
```

## Task 1: Implementing a bump allocator
This task involves creating a memory management system called a Bump Allocator, which efficiently allocates memory in a linear manner. The allocator is tested for various scenarios, including allocating objects of different sizes, handling memory limits, and resetting when all allocations are deallocated. The implementation illustrates type-safe allocation, monitoring of memory usage, and the capability to reset the allocator.

### Elements 
* Allocate memory for objects of various sizes.
* Reset the allocator when all allocations are deallocated, reusing the entire heap.
* Handle allocation failures when memory requests exceed the available capacity.
* Use type-safe allocation to allocate and manipulate objects of specific types.
* Demonstrate memory allocation for single objects and arrays of objects.
* Track memory usage and allocation counts for debugging and testing.
* Print allocation status to the console.

### Implementation Details
**bumpallocator.hpp** file details:

```c++
class BumpAllocator {
private:
    char* heap;          
    char* next;          
    std::size_t capacity; 
    std::size_t used;
    int allocCount;
 ```

This piece of code declares the `BumpAllocator` class including its member variables:

`char* heap`: A pointer to the start of the memory chunk allocated by the bump allocator.

`char* next`: A pointer to the next free memory location within the allocated memory chunk.

`std::size_t capacity`: The total size of the memory chunk managed by the allocator.

`std::size_t used`: Tracks how much of the allocated memory has been consumed.

`int allocCount`: Tracks the number of active allocations, ensuring proper deallocation and allowing the memory to be reset when all allocations are freed.

Alloc template function
```c++
template<typename T>
    T* alloc(std::size_t numObjects = 1) {
        std::size_t requiredSize = sizeof(T) * numObjects;

        if (used + requiredSize > capacity) {
            std::cerr << "Out of memory!\n";
            return nullptr; 
        }

        T* allocatedMemory = reinterpret_cast<T*>(next); 
        next += requiredSize; 
        used += requiredSize; 
        ++allocCount; 

        return allocatedMemory; 
    }
```
This alloc template function allocates memory for N objects of type T. It calculates the required memory size based on the type and number of objects and checks if enough memory is available in the allocated chunk. If sufficient memory exists, it allocates the memory by casting the next pointer to the appropriate type, updates the next pointer and memory usage, and increments the allocation counter before returning a pointer to the allocated memory. If memory is insufficient, it outputs an "Out of memory!" message.
```c++
    explicit BumpAllocator(std::size_t size);
    ~BumpAllocator();
    void dealloc();
    void printStatus() const;
```
These are just declaration of the functions in the header file.

**bumpallocator.cpp** file details: 

**The Constructor**
```c++
BumpAllocator::BumpAllocator(std::size_t size)
    : capacity(size), used(0), allocCount(0) {
    heap = new (std::nothrow) char[size];
    next = heap; 
}
```
This constructor initializes the BumpAllocator with a memory chunk of the specified size. It allocates the memory using new and sets the next pointer to the start of the heap.

**The Destructor**
```c++
BumpAllocator::~BumpAllocator() {
    delete[] heap;
}
```
The destructor releases the memory chunk allocated during the object's lifetime when the object goes out of scope.

**The Deallocator**
```c++
void BumpAllocator::dealloc() {
    if (allocCount > 0) {
        --allocCount; 
    }
    if (allocCount == 0) {
        next = heap;
        used = 0; /
    }
}
```
The `dealloc` function decrements the allocation counter each time it is called. When the `allocCount` reaches zero, it resets the allocator by moving the `next` pointer back to the start of the heap and clearing the used counter.

**The printStatus Function**
```c++
void BumpAllocator::printStatus() const {
    std::cout << "Memory used: " << used << " / " << capacity << " bytes\n";
    std::cout << "Allocations: " << allocCount << "\n";
}
```
The printStatus function provides a utility to display the current memory usage and number of active allocations. It outputs the total memory used relative to the allocator's capacity and the number of active allocations being tracked.

**main.cpp** file details:
```c++
BumpAllocator allocator(1024);
```
Memory of size 1024 bytes is created.

```c++
int* intPtr = allocator.alloc<int>();
    if (intPtr) {
        *intPtr = 42;
        std::cout << "Allocated int: " << *intPtr << "\n";
    }
```
An integer of value 42 is allocated.

```c++
double* doubleArray = allocator.alloc<double>(20);
    if (doubleArray) {
        for (int i = 0; i < 20; ++i) {
            doubleArray[i] = static_cast<double>(i) * 1.5;
            std::cout << "doubleArray[" << i << "] = " << doubleArray[i] << "\n";
        }
    }
```
An array of 20 doubles is allocated, each double value is equal to i*1.5

**Purpose of main file:**
This main file contains the main function where the implemented BumpAllocator is tested. First, a memory chunk of 1024 bytes is created, and memory is allocated for different data types such as int, double, and char, including arrays. The printStatus function is used to monitor the memory usage and allocation status. An attempt is made to allocate more memory than available, which correctly fails as expected. Finally, the memory is deallocated, demonstrating the reset functionality of the allocator.
### Output
![alt text](image.png)
## Task 2: Unit Tests
In this task, unit tests are implemented using the SimpleTest framework to validate the functionality of the `BumpAllocator`. The tests check various scenarios such as basic memory allocation, exceeding memory limits, resetting the allocator, and handling multiple data types

### Elements 
* Validate the functionality of the `BumpAllocator` through automated unit tests.
* Use the SimpleTest framework to define and run test cases.
* Use assertions and test messages to verify expected outcomes.
### Implementation details
The `bumpallocator.cpp` and `bumpallocator.hpp` files were kept the same however a new `bumpallocator_tests.cpp` file was added.

**bumpallocator_tests.cpp** file details:

This file as mentioned in the file structure, integrates the SimpleTest library to validate the functionality of the allocator through different unit tests.

**First Test**
```c++
BumpAllocator bumper(20 * sizeof(int));

int *x = bumper.alloc<int>(10);
TEST_MESSAGE(x != nullptr, "Failed to allocate memory!");

int *y = bumper.alloc<int>(10); 
TEST_MESSAGE(y != nullptr, "Failed to allocate memory!");

int *z = bumper.alloc<int>(10); 
TEST_MESSAGE(z == nullptr, "Should have failed to allocate!");
```
This first test verifies basic memory allocation under limited space. First, it allocates memory for 10 integers, which is expected to succeed. Next, it allocates memory for 5 more integers, which should also succeed. 

**Second Test**
```c++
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
```
This second test ensures that the allocator allocates data successfully for different data types such as int, double, char and float.

**Third Test**
```c++
DEFINE_TEST_G(Bumptest3, BumpAllocator) {
    BumpAllocator allocator(64); 

    int *x = allocator.alloc<int>(10);
    TEST_MESSAGE(x != nullptr, "Failed to allocate memory within bounds!");

    int *y = allocator.alloc<int>(20);
    TEST_MESSAGE(y == nullptr, "Allocation succeeded when it should have failed!");
}
```
This third test checks the allocator behavior when memory limit is exceeded. First it allocates memory for 10 integers (40 bytes) which should succeed since its within the available memory of 64 bytes. However, should fail in the allocation of the other 20 integers due to insufficient space.

**Fourth Test**
```c++
DEFINE_TEST_G(Bumptest4, BumpAllocator) {
    BumpAllocator allocator(128); 
    int *x = allocator.alloc<int>(30); 
    TEST_MESSAGE(x != nullptr, "Failed to allocate memory for 30 integers!");

    r.alloc<int>(10); 
    TEST_MESSAGE(y == nullptr, "Allocator should fail when memory is exhausted!");

    allocator.dealloc(); 
    int *z = allocator.alloc<int>(30); 
    TEST_MESSAGE(z != nullptr, "Allocator did not reset properly after deallocation!");
}
```
This fourth test checks whether the deallocator is functioning correctly. First, the allocator is initialized with 128 bytes of memory. Then, 30 integers (120 bytes) are allocated, which should succeed. Next, an attempt is made to allocate 10 more integers, exceeding the memory limit, which is expected to fail. Finally, after deallocating the memory, another allocation of 30 integers is performed, confirming that the allocator has reset and the memory is available again.
### Output
![alt text](image-1.png)
The output confirms that all tests behaved as expected, validating the functionality of the `BumpAllocator`.

## Task 3: Benchmarking Bump Allocators
This task extends the `BumpAllocator` by introducing a Bump-Down Allocator, which allocates memory from the top of the heap downward. A benchmarking system is implemented to compare the performance of the Bump-Up and Bump-Down allocators under different allocation patterns, including small, large, and mixed allocations. 
### Elements
* Implement a Bump-Down Allocator
* Create benchmarks to test the performance of both the Bump-Up and Bump-Down allocators under different scenarios.

### Implementation Details
**benchmark.hpp** file details:
As outlined in the file structure section, this `benchmark.hpp` file defines a Benchmark class designed for measuring the execution time of functions. 

```c++
#include <chrono>
#include <functional>
#include <iostream>
#include <string>
```
Chrono library is used for precise timing, functional library allows working with callable objects like lambdas and function pointers, iostream library is used to print the benchmark results, and string is included to handle descriptive labels for the benchmarks.
```c++
`static void measure(const std::string& label, Func func, Args&&... args)`
```
The measure method starts by recording the current time using `std::chrono::high_resolution_clock::now()`. It then executes the function, forwarding the provided arguments using std::forward to preserve their types. After execution, it records the end time.
```c++
 auto start = high_resolution_clock::now();

    func(std::forward<Args>(args)...);
        
    auto end = high_resolution_clock::now();

    duration<double, std::nano> duration = end - start;
```
The difference between the start and end times is calculated as the duration of the function execution. The duration is expressed in nanoseconds using `std::chrono::duration<double, std::nano>`. 
 
 **bumpdownallocator.hpp** file details:

 The BumpAllocator class in this implementation has been modified to follow a bump-down allocation strategy instead of the previous bump-up approach. This change reverses the direction of memory allocation, where the bump pointer moves backward in the allocated memory instead of forward. 
 The main difference in the code was in the alloc template function.
```c++
std::size_t alignment = alignof(T);
std::size_t alignedSize = (requiredSize + alignment - 1) & ~(alignment - 1);

if (next - alignedSize < heap) {
    std::cerr << "Out of memory!\n";
    return nullptr; 
}
next -= alignedSize;              
T* allocatedMemory = reinterpret_cast<T*>(next); 
used += alignedSize;               
++allocCount;                          

return allocatedMemory;

```
The alignment ensures that allocated memory adheres to the alignment requirements of the type being allocated. This is achieved by calculating alignedSize, which adjusts the requested size to the nearest multiple of the type's alignment.

The pointer next is then decremented by the alignedSize, and the resulting memory is cast to the desired type T. The condition for checking available memory ensures that the allocation will not proceed if it causes the next pointer to go below the starting address of the memory chunk (heap). If this happens, the function outputs an "Out of memory!" message and returns nullptr.

**bumpuptest.cpp and bumpdowntest.cpp** details:

Both files are tested using the same methods to ensure a fair comparison between the two approaches

```c++
void smallAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        allocator.alloc<int>();
}
```
This function tests the allocator's ability to handle a high number of small allocations. For each iteration of the loop, a single integer is allocated

```c++
void largeAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        allocator.alloc<double>(100);
}
```
This function evaluates the allocator’s behavior when handling larger allocations. In each iteration, it allocates an array of 100 doubles.

```c++
void mixedAllocations(BumpAllocator& allocator, int count) {
    for (int i = 0; i < count; ++i) {
        if (i % 2 == 0)
            allocator.alloc<int>();
        else
            allocator.alloc<double>(10); 
}
```
This function tests a workload with mixed allocation sizes. On even iterations, it allocates a single integer, while on odd iterations, it allocates an array of 10 doubles.
```c++
Benchmark::measure("Small Allocations", smallAllocations, upwardAllocator, 100);

    // Benchmark large allocations
    Benchmark::measure("Large Allocations", largeAllocations, upwardAllocator, 100);

    // Benchmark mixed allocations
    Benchmark::measure("Mixed Allocations", mixedAllocations, upwardAllocator, 100);
```
Here in the main function the number of iterations is specified which is 100 in this case.
### Output
Bump up allocator output
![alt text](image-2.png)

Bump down allocator output
![alt text](image-3.png)

As shown in the images, the bump down allocator has proved to be a more optimized solution.












