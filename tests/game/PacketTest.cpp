/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PacketTest
*/

#include <gtest/gtest.h>
#include "network/Packet.hpp"

using namespace game::network;

// Test: Packet creation with opcode
TEST(PacketTest, CreateWithOpcode)
{
    Packet packet(0x42);

    EXPECT_EQ(packet.getOpcode(), 0x42);
}

// Test: Packet serialization with data
TEST(PacketTest, SerializeInt)
{
    Packet packet(0x01);
    packet << 42;

    auto data = packet.serialize();

    EXPECT_GT(data.size(), 0);

    Packet deserialized = Packet::deserialize(data);
    EXPECT_EQ(deserialized.getOpcode(), 0x01);
}

// Test: Packet deserialization
TEST(PacketTest, DeserializeInt)
{
    Packet packet(0x01);
    packet << 123;

    auto data = packet.serialize();
    Packet deserialized = Packet::deserialize(data);

    int value;
    deserialized >> value;

    EXPECT_EQ(value, 123);
}

// Test: Packet with multiple values
TEST(PacketTest, MultipleValues)
{
    Packet packet(0x05);
    packet << 10 << 20.5F << 30;

    auto data = packet.serialize();
    Packet deserialized = Packet::deserialize(data);

    int v1 = -1;
    int v3 = -1;
    float v2 = -1;
    deserialized >> v1 >> v2 >> v3;

    EXPECT_EQ(v1, 10);
    EXPECT_FLOAT_EQ(v2, 20.5F);
    EXPECT_EQ(v3, 30);
}

// Test: Packet opcode preservation
TEST(PacketTest, OpcodePreserved)
{
    Packet packet(0x99);
    packet << 100;

    auto data = packet.serialize();
    Packet deserialized = Packet::deserialize(data);

    EXPECT_EQ(deserialized.getOpcode(), 0x99);
}
