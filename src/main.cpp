#include "../include/DynamicArray.h"
#include <iostream>
#include <exception>

int main() {
    // Task 1
    std::cout << "Task 1:" << std::endl;

    DynamicArray arrA(3);
    arrA.set(0, 10);
    arrA.set(1, 20);
    arrA.set(2, 30);

    arrA.print();

    std::cout << "Element 1: " << arrA.get(1) << std::endl;

    try {
        arrA.set(0, 150);
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        arrA.set(10, 50);
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        arrA.get(10);
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    // Task 2
    std::cout << "\nTask 2:" << std::endl;

    DynamicArray arrB(arrA);
    arrB.print();

    // Task 3
    std::cout << "\nTask 3:" << std::endl;

    arrA.pushBack(40);
    arrA.print();

    std::cout << "Size: " << arrA.getSize() << std::endl;

    try {
        arrA.pushBack(101);
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    // Task 4
    std::cout << "\nTask 4:" << std::endl;

    std::cout << "Addition: ";
    arrA.add(arrB);
    arrA.print();

    std::cout << "Subtraction: ";
    arrA.subtract(arrB);
    arrA.print();

    return 0;
}
