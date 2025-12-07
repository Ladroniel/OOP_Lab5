#include <gtest/gtest.h>
#include "../src/list.hpp"
#include "../src/memory_resource.hpp"

TEST(ListTest, PushBackAndSize) {
    FixedVectorMemoryResource pool(2048);
    List<int> lst(&pool);
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    ASSERT_EQ(lst.size(), 3);
}

TEST(ListTest, IteratorWorks) {
    FixedVectorMemoryResource pool(2048);
    List<int> lst(&pool);
    lst.push_back(5);
    lst.push_back(7);

    auto it = lst.begin();
    ASSERT_EQ(*it, 5);
    ++it;
    ASSERT_EQ(*it, 7);
}
