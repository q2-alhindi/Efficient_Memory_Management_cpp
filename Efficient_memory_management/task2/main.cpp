#include "my_string.hpp"

int main() {
    // Create a my_string object initialized with "Hello world"
    my_string s("Hello world");
    // Print the content of the string
    s.print();

    {
        // Create a copy of the string s in a new my_string object t
        my_string t = s;
        // Print both s and t to show they contain the same data
        s.print();
        t.print();

        // Print the character at index 1 of the string s
        std::cout << s.getChar(1) << std::endl;
        
        // Print s and t again to confirm they are unchanged
        s.print();
        t.print();
    } // The scope ends here, t will be destroyed, decrementing the reference count

    // Modify the character at index 1 of the string s
    s.setChar(1, 'E');
    // Print the modified string s to show the change
    s.print();
}
