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
    my_string* p = new my_string(s); // Reference count goes to 2
    p->print(); // Hello world [2]
    delete p;
    s.print();
    }
return 0;
}
