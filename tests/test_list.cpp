#include <gtest/gtest.h>
#include "list.hpp"
#include "memory_resource.hpp"

TEST(ListTest, PushBackWorks) {
    FixedVectorMemoryResource pool(512);
    List<int> lst(&pool);

    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);

    EXPECT_EQ(lst.size(), 3u);

    int sum = 0;
    for (int x : lst) sum += x;
    EXPECT_EQ(sum, 6);
}

TEST(ListTest, ClearWorks) {
    FixedVectorMemoryResource pool(512);
    List<int> lst(&pool);

    lst.push_back(42);
    lst.clear();

    EXPECT_TRUE(lst.empty());
}
