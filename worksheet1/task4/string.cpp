#include "my_string.hpp"

// Default constructor
my_string::my_string() : data(new char[1]), ref_count(new int(1)) {
    data[0] = '\0'; // Initialize to empty string
}

// Parameterized constructor
my_string::my_string(const char* str) {
    int length = strlen(str);
    data = new char[length + 1];
    strcpy(data, str); // Copy the string
    ref_count = new int(1);
}

// Copy constructor
my_string::my_string(const my_string& s) : data(s.data), ref_count(s.ref_count) {
    (*ref_count)++; // Increment reference count
}

// Assignment operator
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { // Self-assignment check
        (*ref_count)--; // Decrement the current object's reference count
        if (*ref_count == 0) {
            delete[] data; // Delete current data if no references
            delete ref_count; // Delete current reference count
        }

        // Copy data and reference count from the source object
        data = s.data;
        ref_count = s.ref_count;
        (*ref_count)++; // Increment the new reference count
    }
    return *this;
}

// Destructor
my_string::~my_string() {
    (*ref_count)--; // Decrement reference count
    if (*ref_count == 0) { // If it reaches 0
        delete[] data; // Free the character array
        delete ref_count; // Free the reference count
        std::cout << "Memory freed." << std::endl; // Indicate memory is freed
    }
}


// Get character at index
char my_string::getChar(const int& i) const {
    if (i < 0 || i >= strlen(data)) {
        throw std::out_of_range("Index out of range");
    }
    return data[i];
}

// Set character at index
void my_string::setChar(const int& i,const char& c) {
    if (i < 0 || i >= strlen(data)) {
        throw std::out_of_range("Index out of range");
    }
    data[i] = c; // Set the character at the specified index
}

// Print the string
void my_string::print() const {
    std::cout << data << " [" << *ref_count << "]" << std::endl; // Output the string
}
