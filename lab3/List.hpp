#pragma once

#include <cstddef>

struct stats;

template <typename T> class LinkedList;
template <typename T> stats buble_sort(LinkedList<T>& list);

template <typename T>
class LinkedList {
private:
    struct Node {
        T value;
        Node* next;
        explicit Node(const T& val) : value(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::size_t _size;

    template <typename U> friend stats buble_sort(LinkedList<U>& list);

public:
    LinkedList() : head(nullptr), tail(nullptr), _size(0) {}

    ~LinkedList() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
    }

    void push_tail(const T& value) {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
        ++_size;
    }

    T& operator[](std::size_t index) {
        Node* current = head;
        for (std::size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->value;
    }
    
    std::size_t size() const { return _size; }
};