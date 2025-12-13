#pragma once

template<typename T>
struct Node {
    T value;
    Node* prev = nullptr;
    Node* next = nullptr;

    explicit Node(const T& v) : value(v) {}
    explicit Node(T&& v) : value(static_cast<T&&>(v)) {}
};
