#include <iostream>
#include "list.hpp"
#include "memory_resource.hpp"

int main() {
    FixedVectorMemoryResource pool(1024);
    List<int> lst(&pool);

    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);

    for (int x : lst)
        std::cout << x << " ";

    std::cout << "\n";
    return 0;
}
