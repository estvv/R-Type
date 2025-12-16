/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Components Tests
*/

#include <gtest/gtest.h>
#include "components/Position.hpp"
#include "components/Velocity.hpp"

using namespace rtype::components;

// Test: Position creation
TEST(PositionTest, Creation)
{
    Position pos(10.0F, 20.0F);

    EXPECT_FLOAT_EQ(pos.getX(), 10.0F);
    EXPECT_FLOAT_EQ(pos.getY(), 20.0F);
}

// Test: Position setters
TEST(PositionTest, Setters)
{
    Position pos(0.0F, 0.0F);

    pos.setX(15.5F);
    pos.setY(25.5F);

    EXPECT_FLOAT_EQ(pos.getX(), 15.5f);
    EXPECT_FLOAT_EQ(pos.getY(), 25.5f);
}

// Test: Velocity creation
TEST(VelocityTest, Creation)
{
    Velocity vel(5.0F, 10.0F);

    EXPECT_FLOAT_EQ(vel.getVx(), 5.0F);
    EXPECT_FLOAT_EQ(vel.getVy(), 10.0F);
}

// Test: Velocity setters
TEST(VelocityTest, Setters)
{
    Velocity vel(0.0F, 0.0F);

    vel.setVx(3.0F);
    vel.setVy(7.0F);

    EXPECT_FLOAT_EQ(vel.getVx(), 3.0F);
    EXPECT_FLOAT_EQ(vel.getVy(), 7.0F);
}

// Test: Velocity with zero values
TEST(VelocityTest, ZeroVelocity)
{
    Velocity vel(0.0F, 0.0F);

    EXPECT_FLOAT_EQ(vel.getVx(), 0.0F);
    EXPECT_FLOAT_EQ(vel.getVy(), 0.0F);
}

// Test: Position copy constructor
TEST(PositionTest, CopyConstructor)
{
    Position pos1(100.0F, 200.0F);
    Position pos2(pos1);

    EXPECT_FLOAT_EQ(pos2.getX(), 100.0F);
    EXPECT_FLOAT_EQ(pos2.getY(), 200.0F);
}
