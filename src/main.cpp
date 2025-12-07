#include <iostream>
#include "list.hpp"
#include "memory_resource.hpp"

int main() {
    FixedVectorMemoryResource pool(4096);
    List<int> lst(&pool);

    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);

    for (auto& x : lst) std::cout << x << " ";
    return 0;
}
