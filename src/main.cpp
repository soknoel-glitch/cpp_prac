#include "../include/DynamicArray.h"
#include <iostream>
#include <utility>
#include <cassert>

void processArray(DynamicArray<int> arr) {
    std::cout << "Array in function: " << arr << std::endl;
    std::cout << "Data address: "
              << static_cast<const void*>(arr.begin())
              << std::endl;
}

int main() {
    DynamicArray<int> a(3);
    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    std::cout << "Original array: " << a << std::endl;

    std::cout << "\nTask 1: Copy assignment\n";

    DynamicArray<int> b(2);
    b = a;

    std::cout << "Array B: " << b << std::endl;

    assert(a == b);

    b[0] = 50;

    assert(a.get(0) == 10);

    b = b;
    std::cout << "Self-assignment: " << b << std::endl;

    DynamicArray<int> c(1);
    c = b = a;

    assert(c == a && b == a);

    std::cout << "Chain assignment: " << c << std::endl;

    std::cout << "\nTask 2: Move constructor\n";

    const int* oldData = b.begin();

    DynamicArray<int> d(std::move(b));

    assert(d.begin() == oldData);
    assert(b.getSize() == 0);
    assert(b.begin() == nullptr);

    std::cout << "Array D: " << d << std::endl;
    std::cout << "Array B size: "
              << b.getSize() << std::endl;

    std::cout << "\nTask 3: Move assignment\n";

    DynamicArray<int> e(2);

    oldData = d.begin();

    e = std::move(d);

    assert(e.begin() == oldData);
    assert(d.getSize() == 0);
    assert(d.begin() == nullptr);

    std::cout << "Array E: " << e << std::endl;
    std::cout << "Array D size: "
              << d.getSize() << std::endl;

    e = std::move(e);

    assert(e.getSize() == 3);

    std::cout << "Self-move assignment: "
              << e << std::endl;

    std::cout << "\nTask 4: Copy and move\n";

    std::cout << "Original data address: "
              << static_cast<const void*>(a.begin())
              << std::endl;

    std::cout << "\nPassing by copy:\n";

    processArray(a);

    std::cout << "Array after copy: "
              << a << std::endl;

    std::cout << "\nPassing by move:\n";

    processArray(std::move(a));

    std::cout << "Array size after move: "
              << a.getSize() << std::endl;

    assert(a.getSize() == 0);
    assert(a.begin() == nullptr);

    a.pushBack(25);

    std::cout << "Reused array: " << a << std::endl;

    std::cout << "\nAll tests passed!" << std::endl;

    return 0;
}
