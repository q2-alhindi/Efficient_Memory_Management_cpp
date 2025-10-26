#include "my_string.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>

// Default constructor
my_string::my_string() : data(new char[1]) {
    data[0] = '\0'; // Initialize to empty string
}

// Parameterized constructor
my_string::my_string(const char* str) {
    int length = strlen(str);
    data = new char[length + 1];
    strcpy(data, str); // Copy the string
}

// Copy constructor
my_string::my_string(const my_string& s) {
    data = new char[strlen(s.data) + 1]; // Allocate new memory
    strcpy(data, s.data); // Copy the string data
}

// Assignment operator
my_string& my_string::operator=(const my_string& s) {
    if (this != &s) { // Self-assignment check
        delete[] data; // Delete current data
        data = new char[strlen(s.data) + 1]; // Allocate new memory
        strcpy(data, s.data); // Copy the string data
    }
    return *this;
}

// Destructor
my_string::~my_string() {
    delete[] data; // Free the string data
}

// Get character at index
char my_string::getChar(const int& i) const {
    if (i < 0 || i >= strlen(data)) {
        throw std::out_of_range("Index out of range");
    }
    return data[i];
}

// Set character at index
void my_string::setChar(const int& i, const char& c) {
    if (i < 0 || i >= strlen(data)) {
        throw std::out_of_range("Index out of range");
    }
    data[i] = c; // Set the character at the specified index
}

// Print the string
void my_string::print() const {
    std::cout << data << std::endl; // Output the string
}
