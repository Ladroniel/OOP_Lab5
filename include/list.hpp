#pragma once
#include <memory_resource>
#include <cstddef>
#include "node.hpp"

template<typename T>
class List {
public:
    explicit List(std::pmr::memory_resource* r = std::pmr::get_default_resource())
        : mem_(r) {}

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List(List&& other) noexcept
        : mem_(other.mem_), head_(other.head_), tail_(other.tail_), sz_(other.sz_) {
        other.head_ = other.tail_ = nullptr;
        other.sz_ = 0;
    }

    ~List() { clear(); }

    void push_back(const T& v) {
        void* raw = mem_->allocate(sizeof(Node<T>), alignof(Node<T>));
        Node<T>* n = new (raw) Node<T>(v);

        n->prev = tail_;
        if (tail_) tail_->next = n;
        else head_ = n;

        tail_ = n;
        ++sz_;
    }

    void clear() {
        Node<T>* cur = head_;
        while (cur) {
            Node<T>* next = cur->next;
            cur->~Node<T>();
            cur = next;
        }
        head_ = tail_ = nullptr;
        sz_ = 0;
    }

    std::size_t size() const noexcept { return sz_; }
    bool empty() const noexcept { return sz_ == 0; }

    struct Iterator {
        Node<T>* p;
        T& operator*() const { return p->value; }
        Iterator& operator++() { p = p->next; return *this; }
        bool operator!=(const Iterator& other) const { return p != other.p; }
    };

    Iterator begin() { return { head_ }; }
    Iterator end()   { return { nullptr }; }

private:
    std::pmr::memory_resource* mem_;
    Node<T>* head_ = nullptr;
    Node<T>* tail_ = nullptr;
    std::size_t sz_ = 0;
};
