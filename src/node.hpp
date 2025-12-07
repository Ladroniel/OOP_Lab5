#pragma once
#include <memory>

template<typename T>
struct Node {
    T value;
    Node* prev;
    Node* next;
    Node(const T& v) : value(v), prev(nullptr), next(nullptr) {}
};
