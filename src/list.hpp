#pragma once
#include "node.hpp"
#include "memory_resource.hpp"
#include <iterator>
#include <memory_resource>

template<typename T>
class List {
    std::pmr::memory_resource* mem;
    Node<T>* head;
    Node<T>* tail;
    std::size_t sz;

public:
    explicit List(std::pmr::memory_resource* r) : mem(r), head(nullptr), tail(nullptr), sz(0) {}

    struct Iterator {
        Node<T>* ptr;
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using pointer = T*;
        using reference = T&;

        Iterator(Node<T>* p) : ptr(p) {}
        reference operator*() const { return ptr->value; }
        pointer operator->() const { return &ptr->value; }
        Iterator& operator++() { ptr = ptr->next; return *this; }
        bool operator==(const Iterator& o) const { return ptr == o.ptr; }
        bool operator!=(const Iterator& o) const { return !(*this == o); }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    void push_back(const T& v) {
        Node<T>* n = static_cast<Node<T>*>(mem->allocate(sizeof(Node<T>), alignof(Node<T>)));
        new (n) Node<T>(v);

        if (!head) {
            head = tail = n;
        } else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
        sz++;
    }

    std::size_t size() const { return sz; }
};
