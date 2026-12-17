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

public:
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

    void print() const {
        std::cout << *this << std::endl;
    }

    void set(int index, const T& value) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");

        validate(value);
        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");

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
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size && i < other.size; i++)
                data[i] += other.data[i];
        } else {
            throw std::bad_typeid();
        }
    }

    void subtract(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size && i < other.size; i++)
                data[i] -= other.data[i];
        } else {
            throw std::bad_typeid();
        }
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

    friend std::ostream& operator<<(
        std::ostream& os, const DynamicArray& arr) {
        for (int i = 0; i < arr.size; i++)
            os << arr.data[i] << " ";

        return os;
    }
};

#endif
