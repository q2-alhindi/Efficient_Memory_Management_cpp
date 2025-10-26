#ifndef POINT_HPP
#define POINT_HPP

#include <iostream>

class Point {
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {} // Constructor
    void print() const { // Print method
        std::cout << "Point(" << x << ", " << y << ")" << std::endl;
    }

private:
    int x, y; // Member variables
};

#endif // POINT_HPP

