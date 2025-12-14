/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Entity Tests
*/

#include <gtest/gtest.h>
#include "ecs/Entity.hpp"

using namespace engine::ecs;

// Test: Entity creation
TEST(EntityTest, Creation) {
    Entity e(42);
    EXPECT_EQ(static_cast<int>(e), 42);
}

// Test: Entity comparison
TEST(EntityTest, Comparison) {
    Entity e1(10);
    Entity e2(20);
    Entity e3(10);
    
    EXPECT_NE(e1, e2);
    EXPECT_EQ(e1, e3);
}

// Test: Entity cast to int
TEST(EntityTest, CastToInt) {
    Entity e(100);
    int value = static_cast<int>(e);
    
    EXPECT_EQ(value, 100);
}

// Test: Entity getID
TEST(EntityTest, GetID) {
    Entity e(42);
    
    EXPECT_EQ(e.getID(), 42);
}
