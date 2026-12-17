#include "../include/DynamicArray.h"
#include <iostream>
#include <stdexcept>

DynamicArray::DynamicArray(int size) {
    if (size < 0)
        throw std::invalid_argument("Invalid size");

    this->size = size;
    data = new int[size]{};
}

DynamicArray::DynamicArray(const DynamicArray& other) {
    size = other.size;
    data = new int[size];

    for (int i = 0; i < size; i++)
        data[i] = other.data[i];
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

void DynamicArray::print() const {
    for (int i = 0; i < size; i++)
        std::cout << data[i] << " ";

    std::cout << std::endl;
}

void DynamicArray::set(int index, int value) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");

    if (value < -100 || value > 100)
        throw std::invalid_argument("Invalid value");

    data[index] = value;
}

int DynamicArray::get(int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");

    return data[index];
}

int DynamicArray::getSize() const {
    return size;
}

void DynamicArray::pushBack(int value) {
    if (value < -100 || value > 100)
        throw std::invalid_argument("Invalid value");

    int* newData = new int[size + 1];

    for (int i = 0; i < size; i++)
        newData[i] = data[i];

    newData[size] = value;

    delete[] data;
    data = newData;
    size++;
}

void DynamicArray::add(const DynamicArray& other) {
    for (int i = 0; i < size && i < other.size; i++)
        data[i] += other.data[i];
}

void DynamicArray::subtract(const DynamicArray& other) {
    for (int i = 0; i < size && i < other.size; i++)
        data[i] -= other.data[i];
}
