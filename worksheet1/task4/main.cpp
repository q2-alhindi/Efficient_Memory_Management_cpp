#include "refcounted.hpp"
#include "point.hpp"
#include "my_string.hpp"
#include <iostream>
#include <string>

int main() {
    // Testing with an int
    ReferenceCounted<int> intCount(new int(10));
    std::cout << "int value: " << *intCount.get() << std::endl;
    {
        ReferenceCounted<int> intCopy = intCount;
    }

    // Testing with a double
    ReferenceCounted<double> doubleCount(new double(5.6777));
    std::cout << "double value: " << *doubleCount.get() << std::endl;
    {
        ReferenceCounted<double> doubleCopy = doubleCount;
    }
    // Testing with my_string
    ReferenceCounted<my_string> myStringCount(new my_string("Hello, World!"));
    myStringCount.get()->print();
    {
        ReferenceCounted<my_string> myStringCopy = myStringCount;
        myStringCopy.get()->print();
    }

    // Testing with Point
    ReferenceCounted<Point> pointCount(new Point(5, 10));
    pointCount.get()->print();
    {
        ReferenceCounted<Point> pointCopy = pointCount;
        pointCopy.get()->print();
    }

    return 0;
}
