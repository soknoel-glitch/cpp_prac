#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

class DynamicArray {
private:
    int* data;
    int size;

public:
    DynamicArray(int size);
    DynamicArray(const DynamicArray& other);
    ~DynamicArray();

    void print() const;
    void set(int index, int value);
    int get(int index) const;
    int getSize() const;

    void pushBack(int value);
    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);
};

#endif
