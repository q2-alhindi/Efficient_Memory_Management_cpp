# Worksheet 1

## Overview

This worksheet presents a custom my_string class in C++ that utilizes reference counting for efficient memory management of strings, along with a template class. Organized into four tasks, the implementation includes constructors and operators for flexible object creation and copying while tracking references to optimize memory usage. Additionally, the class features methods for character access, modification, and printing, demonstrating effective memory management and safe copying techniques.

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
cd worksheet1
```
3. To run any of the 4 tasks e.g task1
```bash
cd task1
g++ main.cpp string.cpp -o run
./run
```

 ## File Structure
The first 3 tasks consist of three main files for organization purposes, each serving a specific purpose:

1. **my_string.hpp**
   - **Purpose**: This is the header file that contains the declaration of the `my_string` class, including its member functions and variables. It provides the interface for creating and manipulating string objects.

2. **my_string.cpp**
   - **Purpose**: This implementation file contains the definitions of the member functions declared in `my_string.hpp`. It implements the functionality of the `my_string` class, including constructors, destructor, and string manipulation methods.

3. **main.cpp**
   - **Purpose**: This is the main file that serves as the entry point of the program. It demonstrates the usage of the `my_string` class by creating instances, modifying strings, and displaying outputs.

In task 4, i added the following files:

4. **refcounted.hpp**
- **Purpose**: To implement a `ReferenceCounted` class template for managing shared resources through reference counting.

5. **point.hpp**
- **Purpose**: The purpose of the `Point class` in Task 4 is to serve as a simple, testable object for verifying that the reference counting template class works as intended. 

## Task 1: Implementing a String Class 
 This task involves implementing a my-string class that is later going to utilize reference counting for efficient memory management of strings.

### Elements 
* Create strings using both default and parameterized constructors.
* Copy strings using the copy constructor.
* Modify strings using setChar and retrieve characters using getChar.
* Print the string to the console.

### Implementation Details

**The default constructor** 
```c++
my_string::my_string() : data(new char[1]) {
    data[0] = '\0'; 
}
```
This constructor for `my_string` initializes an empty string which sets data to an empty string ('\0').

**The parameterized constructor**
```c++
my_string::my_string(const char* str) {
    int length = strlen(str);
    data = new char[length + 1];
    strcpy(data, str);
}
```
This constructor creates a `my_string` object from a C-style string (const char*) which allocates memory to hold a copy of the input string, assigns it to data.

**The copy constructor**
```c++
my_string::my_string(const my_string& s) {
    data = new char[strlen(s.data) + 1]; 
    strcpy(data, s.data); 
}
```
This constructor enables efficient copying by sharing data instead of duplicating it. 

**The assignment operator**
```c++
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { 
        delete[] data; 
        data = new char[strlen(s.data) + 1]; 
        strcpy(data, s.data); 
    }
    return *this;
}
```
This operator handles the assignment process, ensuring that the right resources are managed and that memory is handled safely.

### Output
![alt text](image.png)

## Task 2: Implementing Automatic Reference Counting
In Task 2, the my_string class is extended to include automatic reference counting, so that memory is managed based on the number of references to each my_string instance. When the reference count reaches zero, the memory is freed automatically.

### Elements 
* Free memory only when reference count reaches zero, handled by the destructor.

* Print the string along with the reference count using the print method

### Implementation details

**The Constructor**
```c++
my_string::my_string() : data(new char[1]), ref_count(new int(1)) {
    data[0] = '\0'; 
}
```
The `ref_count` variable is added to the constructor in this task to handle the reference counting.

**The Parameterised Constructor**
```c++
my_string::my_string(const char* str) {
    int length = strlen(str);
    data = new char[length + 1];
    strcpy(data, str); // Copy the string
    ref_count = new int(1);
}
```
The `ref_count` variable is initialised which is intended to track how many instances of my_string are sharing the same underlying data. It is set to 1 because this new instance is the only one referencing the newly created string at this point.

**The copy constructor**
```c++
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    (*ref_count)++; // Increment reference count
}
```
The reference count is incremented by 1 when a new instance sharing the same memory address is created.

**The Assignement Operator**
```c++
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { 
        (*ref_count)--; 
        if (*ref_count == 0) {
            delete[] data; 
            delete ref_count; 
        }
        data = s.data;
        ref_count = s.ref_count;
        (*ref_count)++;
    }
    return *this;
}
```
This implementation decrements the reference count of the current object and checks if it has reached zero before deallocating memory. Afterward, it shares the data and reference count from the assigned object, incrementing the reference count to reflect the new association. This approach improves resource handling and prevents memory leaks while maintaining efficient data sharing.
**The destructor**
```c++
my_string::~my_string() {
    (*ref_count)--;  
    if (*ref_count == 0) {
        delete[] data;     
        delete ref_count;  
    }
}
```
The destructor manages memory by safely deallocating resources only when no other references remain. It first decrements the reference count and deallocates memory only when the count reaches zero, ensuring efficient memory management and preventing leaks.

### Output
![alt text](image-1.png)

## Task 3: Demonstrating Reference Count of Zero
This task involves modifying the destructor along with changing the main function to test the behaviour.

### Elements

* Test and verify the case when the reference count reaches zero, ensuring that memory is freed correctly.

### Implementation Details

This is the destructor which is slightly changed in this task to demonstrate when the reference count reaches 0.
```c++
my_string::~my_string() {
    (*ref_count)--; 
    if (*ref_count == 0) { 
        delete[] data; 
        delete ref_count;
        std::cout << "Memory freed." << std::endl; 
    }
}
```
The main function
```c++
#include "my_string.hpp"
int main() {
    my_string s("Hello world");
    s.print();
    {
        my_string t = s;
        s.print();
        t.print();
        {
            my_string x = s;
            x.print();
        }
        s.print();
    }
    {
        s.print();
        my_string* p = new my_string(s);
        p->print();
        delete p;
        s.print();
    }
    return 0;
}
```
The `main` function is structured in that way for this task to test the reference counting mechanism of the `my_string` class. This design allows the observing of how reference counting operates as objects are created and destroyed across different scopes. It demonstrates how the reference count increases when new instances share the same data and how it decreases as those instances go out of scope, ultimately reaching zero to trigger memory deallocation.

### Output
![alt text](image-2.png)

## Task 4: Implementing a Template Class for Reference Counting 
In Task 4, we transition from implementing reference counting directly within the my_string class to creating a versatile reference counting template class. This template will serve as a container that can manage reference counting for any class, promoting code reuse and flexibility.

### Elements
* Design a Template Class for Reference Counting
* Test Reference Counting with a Simple Class (Point)

### Implementation Details 

**Template class implementation**
```c++
template <typename T>
class ReferenceCounted {
public:
    ReferenceCounted(T* ptr) 
        : data(ptr), ref_count(new int(1)) {
        std::cout << "Variable created, Reference count: " << *ref_count << std::endl;
    }
    ReferenceCounted(const ReferenceCounted& other)
        : data(other.data), ref_count(other.ref_count) {
        (*ref_count)++;
        std::cout << "Variable copied, Reference count: " << *ref_count << std::endl;
    }
    ~ReferenceCounted() {
        (*ref_count)--;
        std::cout << "Destroying variable, Reference count: " << *ref_count << std::endl;
        if (*ref_count == 0) {
            delete data;
            delete ref_count;
            std::cout << "Memory freed." << std::endl;
        }
    }
}
```
This snippet illustrates the constructor, copy constructor, and destructor of the reusable `ReferenceCounted` template class. These functions operate in the same way as they did in the `my_string` class, but they are now encapsulated in `ReferenceCounted` for broader application. This setup allows `ReferenceCounted` to manage reference counting for any class, enhancing code reuse and flexibility. All other functions in the my_string class also function the same way in this template.

**Point class implementation**
```c++
class Point {
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {} // Constructor
    void print() const { // Print method
        std::cout << "Point(" << x << ", " << y << ")" << std::endl;
    }

private:
    int x, y; // Member variables
};
```
The `Point class`, with its basic x and y coordinates and a simple `print` function, is used to test the functionality of the `ReferenceCounted` template. By applying `ReferenceCounted` to a class as straightforward as `Point`, we can focus on verifying the correctness of reference counting mechanics before integrating them with more complex classes like `my_string`.

**Main function implementation**
The main function in this code serves as a comprehensive test for the ReferenceCounted template class. It demonstrates how reference counting works with different data types—int, double, string, and Point. By creating and copying these ReferenceCounted objects within various scopes, the program tests the automatic incrementing and decrementing of reference counts and memory management.

Testing with an integer
```c++
ReferenceCounted<int> intCount(new int(10));
```
Testing with a double
```c++
ReferenceCounted<double> doubleCount(new double(5.6777));
```
Testing with a string
```c++
ReferenceCounted<std::string> stringCount(new std::string("Hello, template!"));
```
Testing with a point
```c++
ReferenceCounted<Point> pointCount(new Point(5, 10));
```

### Output
![alt text](image-3.png)
The output demonstrates when each variable is created, copied, and destroyed, providing clear visibility into the reference counting mechanism. At the end, it shows how each variable is fully destroyed when its reference count reaches zero, indicating that the associated memory has been successfully freed. This ensures effective memory management and prevents memory leaks.











