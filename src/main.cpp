#include "../include/DynamicArray.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <typeinfo>

int main() {
    std::cout << "Task 1: Index operator\n";

    DynamicArray<int> a(3);
    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    std::cout << "Array A: " << a << std::endl;
    std::cout << "A[1]: " << static_cast<int>(a[1])
              << std::endl;

    const DynamicArray<int>& ca = a;
    std::cout << "Const A[0]: " << ca[0] << std::endl;

    try {
        a[10] = 5;
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        a[0] = 150;
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\nTask 2: Comparison operators\n";

    DynamicArray<int> b(a);

    std::cout << std::boolalpha;
    std::cout << "A == B: " << (a == b) << std::endl;

    b[0] = 5;

    std::cout << "A != B: " << (a != b) << std::endl;

    std::cout << "\nTask 3: Arithmetic operators\n";

    a += b;
    std::cout << "A += B: " << a << std::endl;

    a -= b;
    std::cout << "A -= B: " << a << std::endl;

    a += 5;
    std::cout << "A += 5: " << a << std::endl;

    a -= 5;
    std::cout << "A -= 5: " << a << std::endl;

    DynamicArray<int> c(2);
    c[0] = 1;
    c[1] = 2;

    a += c;
    std::cout << "Different sizes: " << a << std::endl;
    a -= c;

    std::cout << "\nTask 4: Iterators\n";

    for (const auto& x : ca) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    for (auto& x : a) {
        x += 1;
    }

    std::cout << "Modified array: " << a << std::endl;

    std::cout << "\nPrevious tasks\n";

    std::cout << "Distance: " << a.distance(b)
              << std::endl;

    DynamicArray<double> d(2);
    d[0] = 1.5;
    d[1] = 150.7;

    std::cout << "Double array: " << d << std::endl;

    DynamicArray<std::string> s(2);
    s[0] = "Hello";
    s[1] = "World";
    s.pushBack("C++");

    std::cout << "String array: " << s << std::endl;

    try {
        s += s;
    } catch (const std::bad_typeid& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
