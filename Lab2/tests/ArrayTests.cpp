#include "Lab2.h"

#include <gtest/gtest.h>
#include <vector>

TEST(ArrayTests, AppendAndIndex)
{
    Array<int> arr;
    for (int i = 0; i < 5; ++i) {
        arr.insert(i + 1);
    }

    EXPECT_EQ(arr.size(), 5);
    for (int i = 0; i < arr.size(); ++i) {
        EXPECT_EQ(arr[i], i + 1);
    }
}

TEST(ArrayTests, InsertAtIndexShiftsElements)
{
    Array<int> arr;
    arr.insert(1);
    arr.insert(3);
    arr.insert(1, 2);

    ASSERT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTests, RemoveShiftsLeft)
{
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);
    arr.insert(3);

    arr.remove(1);

    ASSERT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

TEST(ArrayTests, ForwardIteratorCoversAllElements)
{
    Array<int> arr;
    for (int i = 0; i < 5; ++i) {
        arr.insert(i + 1);
    }

    int sum = 0;
    for (auto it = arr.iterator(); it.hasNext(); it.next()) {
        sum += it.get();
    }

    EXPECT_EQ(sum, 15);
}

TEST(ArrayTests, ReverseIteratorWalksBackwards)
{
    Array<int> arr;
    for (int i = 0; i < 4; ++i) {
        arr.insert(i + 1);
    }

    std::vector<int> values;
    for (auto it = arr.reverseIterator(); it.hasNext(); it.next()) {
        values.push_back(it.get());
    }

    std::vector<int> expected{4, 3, 2, 1};
    EXPECT_EQ(values, expected);
}

TEST(ArrayTests, CopyCreatesIndependentStorage)
{
    Array<int> original;
    original.insert(10);
    original.insert(20);

    Array<int> copy = original;
    copy[0] = 99;

    EXPECT_EQ(original[0], 10);
    EXPECT_EQ(copy[0], 99);
    EXPECT_EQ(copy.size(), original.size());
}

TEST(ArrayTests, MoveTransfersOwnership)
{
    Array<int> original;
    original.insert(5);
    original.insert(6);

    Array<int> moved = std::move(original);

    EXPECT_EQ(original.size(), 0);
    ASSERT_EQ(moved.size(), 2);
    EXPECT_EQ(moved[0], 5);
    EXPECT_EQ(moved[1], 6);
}

TEST(ArrayTests, GrowthAllocatesMoreSpace)
{
    Array<int> arr(2);
    for (int i = 0; i < 20; ++i) {
        arr.insert(i, i);
    }

    ASSERT_EQ(arr.size(), 20);
    for (int i = 0; i < arr.size(); ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

