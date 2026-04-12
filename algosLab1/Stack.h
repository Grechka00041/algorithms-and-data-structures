#ifndef STACK_H
#define STACK_H

#include "DoubleLinkedList.h"

template <typename T>
class Stack {
public:
    Stack() = default;
    ~Stack() = default;

    void push(T data);
    T pop();
    T peek() const;
    bool isEmpty() const;
    int size() const;

private:
    DoubleLinkedList<T> list;
};

template <typename T>
void Stack<T>::push(T data) {
    list.add(data);
}

template <typename T>
T Stack<T>::pop() {
    if (isEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    int lastIndex = list.getSize() - 1;
    return list.remove(lastIndex);
}

template <typename T>
T Stack<T>::peek() const {
    if (isEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    int lastIndex = list.getSize() - 1;
    return list.get(lastIndex);
}

template <typename T>
bool Stack<T>::isEmpty() const {
    return list.isEmpty();
}

template <typename T>
int Stack<T>::size() const {
    return list.getSize();
}

#endif