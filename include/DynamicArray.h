#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <cmath>
#include <memory>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    static void validate(const T& value) {
        if constexpr (std::is_integral_v<T>) {
            if (value > 100)
                throw std::invalid_argument("Invalid value");

            if constexpr (std::is_signed_v<T>) {
                if (value < -100)
                    throw std::invalid_argument("Invalid value");
            }
        }
    }

    void checkIndex(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");
    }

public:
    class ElementProxy {
    private:
        DynamicArray& array;
        int index;

    public:
        ElementProxy(DynamicArray& array, int index)
            : array(array), index(index) {}

        operator const T&() const {
            return array.data[index];
        }

        ElementProxy& operator=(const T& value) {
            array.set(index, value);
            return *this;
        }

        ElementProxy& operator=(const ElementProxy& other) {
            return *this = static_cast<const T&>(other);
        }
    };

    DynamicArray(int size) {
        if (size < 0)
            throw std::invalid_argument("Invalid size");

        this->size = size;
        data = new T[size]{};
    }

    DynamicArray(const DynamicArray& other) {
        size = other.size;
        std::unique_ptr<T[]> temp(new T[size]);

        for (int i = 0; i < size; i++)
            temp[i] = other.data[i];

        data = temp.release();
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other)
            return *this;

        std::unique_ptr<T[]> temp(new T[other.size]);

        for (int i = 0; i < other.size; i++)
            temp[i] = other.data[i];

        delete[] data;
        data = temp.release();
        size = other.size;

        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data(other.data), size(other.size) {

        other.data = nullptr;
        other.size = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other)
            return *this;

        delete[] data;

        data = other.data;
        size = other.size;

        other.data = nullptr;
        other.size = 0;

        return *this;
    }

    void print() const {
        std::cout << *this << std::endl;
    }

    void set(int index, const T& value) {
        checkIndex(index);
        validate(value);
        data[index] = value;
    }

    T get(int index) const {
        checkIndex(index);
        return data[index];
    }

    int getSize() const {
        return size;
    }

    void pushBack(const T& value) {
        validate(value);

        std::unique_ptr<T[]> newData(new T[size + 1]);

        for (int i = 0; i < size; i++)
            newData[i] = data[i];

        newData[size] = value;

        delete[] data;
        data = newData.release();
        size++;
    }

    void add(const DynamicArray& other) {
        *this += other;
    }

    void subtract(const DynamicArray& other) {
        *this -= other;
    }

    double distance(const DynamicArray& other) const {
        if constexpr (std::is_arithmetic_v<T>) {
            if (size != other.size)
                throw std::invalid_argument("Different sizes");

            double sum = 0;

            for (int i = 0; i < size; i++) {
                double diff = static_cast<double>(data[i])
                            - static_cast<double>(other.data[i]);
                sum += diff * diff;
            }

            return std::sqrt(sum);
        } else {
            throw std::bad_typeid();
        }
    }

    ElementProxy operator[](int index) {
        checkIndex(index);
        return ElementProxy(*this, index);
    }

    const T& operator[](int index) const {
        checkIndex(index);
        return data[index];
    }

    bool operator==(const DynamicArray& other) const {
        if (size != other.size)
            return false;

        for (int i = 0; i < size; i++) {
            if (!(data[i] == other.data[i]))
                return false;
        }

        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size && i < other.size; i++)
                data[i] += other.data[i];
        } else {
            throw std::bad_typeid();
        }

        return *this;
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size && i < other.size; i++)
                data[i] -= other.data[i];
        } else {
            throw std::bad_typeid();
        }

        return *this;
    }

    DynamicArray& operator+=(const T& value) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size; i++)
                data[i] += value;
        } else {
            throw std::bad_typeid();
        }

        return *this;
    }

    DynamicArray& operator-=(const T& value) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size; i++)
                data[i] -= value;
        } else {
            throw std::bad_typeid();
        }

        return *this;
    }

    T* begin() {
        return data;
    }

    T* end() {
        return size == 0 ? data : data + size;
    }

    const T* begin() const {
        return data;
    }

    const T* end() const {
        return size == 0 ? data : data + size;
    }

    friend std::ostream& operator<<(
        std::ostream& os, const DynamicArray& arr) {

        for (int i = 0; i < arr.size; i++)
            os << arr.data[i] << " ";

        return os;
    }
};

#endif
