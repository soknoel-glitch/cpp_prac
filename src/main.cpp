
#include "../include/DynamicArray.h"
#include <iostream>
#include <stdexcept>
#include <new>
#include <cstdlib>

bool failAllocation = false;

void* operator new[](std::size_t size) {
    if (failAllocation)
        throw std::bad_alloc();

    if (void* ptr = std::malloc(size == 0 ? 1 : size))
        return ptr;

    throw std::bad_alloc();
}

void operator delete[](void* ptr) noexcept {
    std::free(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept {
    std::free(ptr);
}

int main() {
    DynamicArray arrA(3);
    arrA.set(0, 10);
    arrA.set(1, 20);
    arrA.set(2, 30);
    arrA.print();

    DynamicArray arrB(arrA);
    arrA.pushBack(40);

    std::cout << "Addition: ";
    arrA.add(arrB);
    arrA.print();

    std::cout << "Subtraction: ";
    arrA.subtract(arrB);
    arrA.print();

    try {
        arrA.get(10);
    } catch (const std::out_of_range& e) {
        std::cout << "out_of_range: " << e.what() << std::endl;
    }

    try {
        arrA.set(0, 150);
    } catch (const std::invalid_argument& e) {
        std::cout << "invalid_argument: " << e.what() << std::endl;
    }

    try {
        failAllocation = true;
        DynamicArray arrC(10);
    } catch (const std::bad_alloc& e) {
        failAllocation = false;
        std::cout << "bad_alloc: " << e.what() << std::endl;
    }

    return 0;
}
