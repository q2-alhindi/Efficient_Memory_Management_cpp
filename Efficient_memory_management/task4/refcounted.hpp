#ifndef REFERENCE_COUNTED_HPP
#define REFERENCE_COUNTED_HPP

#include <iostream>

template <typename T>
class ReferenceCounted {
public:
    ReferenceCounted(T* ptr) 
        : data(ptr), ref_count(new int(1)) {
        std::cout << "Variable created, Reference count: " << *ref_count << std::endl;
    }

    // Copy constructor
    ReferenceCounted(const ReferenceCounted& other)
        : data(other.data), ref_count(other.ref_count) {
        (*ref_count)++;
        std::cout << "Variable copied, Reference count: " << *ref_count << std::endl;
    }

    // Assignment operator
    ReferenceCounted& operator=(const ReferenceCounted& other) {
        if (this != &other) {
            (*ref_count)--; // Decrement current count
            if (*ref_count == 0) {
                delete data;
                delete ref_count;
            }
            data = other.data;
            ref_count = other.ref_count;
            (*ref_count)++;
        }
        return *this;
    }

    // Destructor
    ~ReferenceCounted() {
        (*ref_count)--;
        std::cout << "Destroying variable, Reference count: " << *ref_count << std::endl;
        if (*ref_count == 0) {
            delete data;
            delete ref_count;
            std::cout << "Memory freed." << std::endl;
        }
    }

    T* get() const { return data; }
    int count() const { return *ref_count; }

private:
    T* data;
    int* ref_count;
};

#endif // REFERENCE_COUNTED_HPP
