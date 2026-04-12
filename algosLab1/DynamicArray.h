#ifndef ALGOS_DYNAMICARRAY_H
#define ALGOS_DYNAMICARRAY_H

#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    T* array = new T[capacity];
    int size = 0;
    int capacity = 2;
    void resize();

public:
    DynamicArray();
    DynamicArray(int initialCapacity);
    ~DynamicArray();

    void add(T value);
    void add(int index, T value);
    void remove(int index);
    T get(int index) const;
    void set(int index, T value);
    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;
};

template <typename T>
DynamicArray<T>::DynamicArray(){
}

template <typename T>
DynamicArray<T>::DynamicArray(int capacity){
    if (!(capacity <= 0)) {
        this->capacity = capacity;
    }
    array = new T[capacity];
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] array;
    array = nullptr;
}

template <typename T>
void DynamicArray<T>::resize() {
    capacity *= 2;
    T* newData = new T[capacity];

    for (int i = 0; i < size; i++) {
        newData[i] = array[i];
    }

    delete[] array;
    array = newData;
}

template <typename T>
void DynamicArray<T>::add(T value) {
    if (size >= capacity) {
        resize();
    }
    array[size] = value;
    size++;
}

template <typename T>
void DynamicArray<T>::add(int index, T value) {
    if (index < 0 || index > size) {
        throw std::out_of_range("Некорректный индекс");
    }

    if (size >= capacity) {
        resize();
    }

    for (int i = size; i > index; i--) {
        array[i] = array[i - 1];
    }

    array[index] = value;
    size++;
}

template <typename T>
void DynamicArray<T>::remove(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }

    for (int i = index; i < size - 1; i++) {
        array[i] = array[i + 1];
    }

    size--;
}

template <typename T>
T DynamicArray<T>::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }
    return array[index];
}

template <typename T>
void DynamicArray<T>::set(int index, T value) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }
    array[index] = value;
}

template <typename T>
int DynamicArray<T>::getSize() const {
    return size;
}

template <typename T>
int DynamicArray<T>::getCapacity() const {
    return capacity;
}

template <typename T>
bool DynamicArray<T>::isEmpty() const {
    return size == 0;
}

#endif //ALGOS_DYNAMICARRAY_H