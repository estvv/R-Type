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
    Position pos(10, 20);

    EXPECT_EQ(pos.getX(), 10);
    EXPECT_EQ(pos.getY(), 20);
}

// Test: Position setters
TEST(PositionTest, Setters)
{
    Position pos(0, 0);

    pos.setX(15);
    pos.setY(25);

    EXPECT_EQ(pos.getX(), 15);
    EXPECT_EQ(pos.getY(), 25);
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
    Position pos1(100, 200);
    Position pos2(pos1);

    EXPECT_EQ(pos2.getX(), 100);
    EXPECT_EQ(pos2.getY(), 200);
}
