#include "../include/DynamicArray.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <typeinfo>

int main() {
    DynamicArray<int> a(3);
    a.set(0, 10);
    a.set(1, 20);
    a.set(2, 30);

    DynamicArray<int> b(a);
    b.set(0, 15);

    std::cout << "Array A: " << a << std::endl;
    std::cout << "Array B: " << b << std::endl;
    std::cout << "Distance: " << a.distance(b) << std::endl;

    DynamicArray<double> d(2);
    d.set(0, 1.5);
    d.set(1, 150.7);

    std::cout << "Double array: " << d << std::endl;

    DynamicArray<std::string> s(2);
    s.set(0, "Hello");
    s.set(1, "World");
    s.pushBack("C++");

    std::cout << "String array: " << s << std::endl;

    try {
        a.set(0, 150);
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        a.get(10);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        s.distance(s);
    } catch (const std::bad_typeid& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        a.pushBack(40);
        a.distance(b);
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
