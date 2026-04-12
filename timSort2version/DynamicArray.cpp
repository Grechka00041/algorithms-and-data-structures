#include "DynamicArray.h"

DynamicArray::DynamicArray(){
    array = new int[capacity]();
}

DynamicArray::DynamicArray(int initialCapacity) {
    if (initialCapacity <= 0) {
        throw std::invalid_argument("Размерность должна быть положительной");
    }
    this->capacity = initialCapacity;
    array = new int[capacity]();
}

DynamicArray::~DynamicArray() {
    delete[] array;
    array = nullptr;
}

void DynamicArray::resize() {
    int newCapacity = capacity * 2;
    int* newData = new int[newCapacity]();

    for (int i = 0; i < size; i++) {
        newData[i] = array[i];
    }

    delete[] array;
    array = newData;
    capacity = newCapacity;
}

void DynamicArray::add(int value) {
    if (size >= capacity) {
        resize();
    }
    array[size] = value;
    ++size;
}

void DynamicArray::add(int index, int value) {
    if (index < 0 || index > size) {
        throw std::out_of_range("Некорректный индекс");
    }

    if (size >= capacity) {
        resize();
    }

    for (int i = size; i > index; --i) {
        array[i] = array[i - 1];
    }

    array[index] = value;
    ++size;
}

void DynamicArray::remove(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }

    for (int i = index; i < size - 1; ++i) {
        array[i] = array[i + 1];
    }

    --size;
}

int DynamicArray::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }
    return array[index];
}

void DynamicArray::set(int index, int value) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Некорректный индекс");
    }
    array[index] = value;
}

int DynamicArray::getSize() const {
    return size;
}


int DynamicArray::getCapacity() const {
    return capacity;
}

bool DynamicArray::isEmpty() const {
    return size == 0;
}

void DynamicArray::swap(int i, int j) {
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
}

void DynamicArray::copyOfRange(DynamicArray src, int startSrc, int startDest, int copyLength) {
    if (copyLength <= 0) return;
    if (startSrc < 0 || startSrc + copyLength > src.getSize()){
        throw std::out_of_range("Source range out of bounds");
    }
    if (startDest < 0 || startDest + copyLength > size){
        throw std::out_of_range("Destination range out of bounds");
    }
    for (int i = 0; i < copyLength; ++i) {
        array[startDest + i] = src.get(startSrc + i);
    }
}

void DynamicArray::reverse(int left, int right) {
    while (left < right) {
        swap(left, right);
        ++left;
        --right;
    }
}

void DynamicArray::print() {
    for (int i = 0; i < size; i++) {
        std::cout << array[i] << " ";
    }
}