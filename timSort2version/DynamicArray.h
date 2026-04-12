#ifndef ALGOS_DYNAMICARRAY_H
#define ALGOS_DYNAMICARRAY_H

#include <iostream>

class DynamicArray {
private:
    int size = 0;
    int capacity = 2;
    int* array = nullptr;
public:
    DynamicArray();
    DynamicArray(int initialCapacity);
    ~DynamicArray();
    void clear() {
        size = 0;
    }
    void add(int value);
    void add(int index, int value);
    void remove(int index);
    int get(int index) const;
    void set(int index, int value);
    int getSize() const;
    void resize();
    int getCapacity() const;
    bool isEmpty() const;
    void swap(int i, int j);
    void copyOfRange(DynamicArray src, int startSrc, int startDest, int copyLength);
    void reverse(int left, int right);
    void print();
};


#endif //ALGOS_DYNAMICARRAY_H