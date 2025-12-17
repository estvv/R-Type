/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RegistryTest
*/

#include "ecs/Registry.hpp"
#include <gtest/gtest.h>
#include "ecs/Entity.hpp"

using namespace engine::ecs;

// Test fixture for Registry tests
class RegistryTest : public ::testing::Test
{
    protected:
        Registry registry;
};

// Test: Spawn entities
TEST_F(RegistryTest, SpawnEntity)
{
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();

    EXPECT_EQ(static_cast<int>(e1), 0);
    EXPECT_EQ(static_cast<int>(e2), 1);
}

// Test: Kill entity
TEST_F(RegistryTest, KillEntity)
{
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();
    (void)e2;

    registry.killEntity(e1);

    Entity e3 = registry.spawnEntity();
    EXPECT_EQ(static_cast<int>(e3), static_cast<int>(e1));
}

// Test: Register component
TEST_F(RegistryTest, RegisterComponent)
{
    struct TestComponent
    {
            int value;
            TestComponent(int v = 0) :
                value(v)
            {
            }
    };

    auto &components = registry.registerComponent<TestComponent>();
    EXPECT_EQ(components.size(), 0);
}

// Test: Add component to entity
TEST_F(RegistryTest, AddComponent)
{
    struct TestComponent
    {
            int value;
            TestComponent(int v = 0) :
                value(v)
            {
            }
    };

    registry.registerComponent<TestComponent>();
    Entity e = registry.spawnEntity();

    registry.addComponent(e, TestComponent(42));

    auto &components = registry.getComponents<TestComponent>();
    ASSERT_TRUE(components[static_cast<size_t>(e)].has_value());
    EXPECT_EQ(components[static_cast<size_t>(e)]->value, 42);
}

// Test: Remove component from entity
TEST_F(RegistryTest, RemoveComponent)
{
    struct TestComponent
    {
            int value;
            TestComponent(int v = 0) :
                value(v)
            {
            }
    };

    registry.registerComponent<TestComponent>();
    Entity e = registry.spawnEntity();

    registry.addComponent(e, TestComponent(42));
    registry.removeComponent<TestComponent>(e);

    auto &components = registry.getComponents<TestComponent>();
    EXPECT_FALSE(components[static_cast<size_t>(e)].has_value());
}

// Test: Emplace component
TEST_F(RegistryTest, EmplaceComponent)
{
    struct TestComponent
    {
            int x, y;
            TestComponent(int a, int b) :
                x(a), y(b)
            {
            }
    };

    registry.registerComponent<TestComponent>();
    Entity e = registry.spawnEntity();

    registry.emplaceComponent<TestComponent>(e, 10, 20);

    auto &components = registry.getComponents<TestComponent>();
    ASSERT_TRUE(components[static_cast<size_t>(e)].has_value());
    EXPECT_EQ(components[static_cast<size_t>(e)]->x, 10);
    EXPECT_EQ(components[static_cast<size_t>(e)]->y, 20);
}
