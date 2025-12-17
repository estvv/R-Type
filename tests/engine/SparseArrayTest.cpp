/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** SparseArray Tests
*/

#include "ecs/SparseArray.hpp"
#include <gtest/gtest.h>

using namespace engine::ecs;

// Test fixture for SparseArray tests
class SparseArrayTest : public ::testing::Test
{
    protected:
        struct TestComponent
        {
                int value;
                TestComponent(int v = 0) :
                    value(v)
                {
                }
        };

        SparseArray<TestComponent> array;
};

// Test: Insert at position
TEST_F(SparseArrayTest, InsertAt)
{
    array.insertAt(0, TestComponent(42));

    ASSERT_TRUE(array[0].has_value());
    EXPECT_EQ(array[0]->value, 42);
}

// Test: Emplace at position
TEST_F(SparseArrayTest, EmplaceAt)
{
    array.emplaceAt(0, 99);

    ASSERT_TRUE(array[0].has_value());
    EXPECT_EQ(array[0]->value, 99);
}

// Test: Erase element
TEST_F(SparseArrayTest, Erase)
{
    array.insertAt(0, TestComponent(42));
    array.erase(0);

    EXPECT_FALSE(array[0].has_value());
}

// Test: Get index
TEST_F(SparseArrayTest, GetIndex)
{
    array.insertAt(5, TestComponent(42));

    EXPECT_TRUE(array[5].has_value());
    EXPECT_FALSE(array[3].has_value());
}

// Test: Size grows with inserts
TEST_F(SparseArrayTest, SizeGrows)
{
    size_t initial_size = array.size();

    array.insertAt(10, TestComponent(42));

    EXPECT_GT(array.size(), initial_size);
    EXPECT_GE(array.size(), 11);
}

// Test: Iterator
TEST_F(SparseArrayTest, Iterator)
{
    array.insertAt(0, TestComponent(1));
    array.insertAt(2, TestComponent(3));
    array.insertAt(4, TestComponent(5));

    int count = 0;
    for (auto &opt : array) {
        if (opt.has_value()) {
            count++;
        }
    }

    EXPECT_EQ(count, 3);
}

// Test: Const iterator
TEST_F(SparseArrayTest, ConstIterator)
{
    array.insertAt(0, TestComponent(1));
    array.insertAt(1, TestComponent(2));

    const SparseArray<TestComponent> &const_array = array;

    int sum = 0;
    for (const auto &opt : const_array) {
        if (opt.has_value()) {
            sum += opt->value;
        }
    }

    EXPECT_EQ(sum, 3);
}
