#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include <iostream>
#include <optional>
#include <stdexcept>

template <typename T>
class DoubleLinkedList {

public:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(T num);
    };

    void add(T num);
    void add(int index, T num);
    T get(int index) const;
    T remove(int index);
    T set(int index, T num);
    bool isEmpty() const;
    int getSize() const;
    Node* getTail() const;
    Node* getHead() const;
    ~DoubleLinkedList();

private:
    double size = 0;
    Node* head = nullptr;
    Node* tail = nullptr;
};

template <typename T>
DoubleLinkedList<T>::Node::Node(T num) {
    this->data = num;
    this->next = nullptr;
    this->prev = nullptr;
}
template <typename T>
void DoubleLinkedList<T>::add(T num) {
    Node* newNode = new Node(num);

    if (head == nullptr) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

template <typename T>
void DoubleLinkedList<T>::add(int index, T num) {
    if (index < 0 || index > size) {
        throw std::out_of_range("Введен некорректный индекс");
    }

    if (index == size) {
        add(num);
        return;
    }

    if (index == 0) {
        Node* newNode = new Node(num);
        newNode->next = head;
        if (head != nullptr) {
            head->prev = newNode;
        }
        head = newNode;
        if (tail == nullptr) {
            tail = head;
        }
        size++;
        return;
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    Node* newNode = new Node(num);

    newNode->next = current;
    newNode->prev = current->prev;
    current->prev->next = newNode;
    current->prev = newNode;

    size++;
}

template <typename T>
T DoubleLinkedList<T>::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Введен некорректный индекс");
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    return current->data;
}

template <typename T>
T DoubleLinkedList<T>::remove(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Введен некорректный индекс");
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    T num = current->data;

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        head = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        tail = current->prev;
    }
    delete current;
    size--;
    return num;
}

template <typename T>
T DoubleLinkedList<T>::set(int index, T num) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Введен некорректный индекс");
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    T oldNum = current->num;
    current->num = num;
    return oldNum;
}

template <typename T>
bool DoubleLinkedList<T>::isEmpty() const {
    return size == 0;
}

template <typename T>
int DoubleLinkedList<T>::getSize() const {
    return size;
}

template <typename T>
typename DoubleLinkedList<T>::Node* DoubleLinkedList<T>::getTail() const {
    return tail;
}

template <typename T>
typename DoubleLinkedList<T>::Node* DoubleLinkedList<T>::getHead() const {
    return head;
}

template <typename T>
DoubleLinkedList<T>::~DoubleLinkedList() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

#endif