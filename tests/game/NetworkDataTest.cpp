/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** NetworkData Tests
*/

#include <gtest/gtest.h>
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/Endpoint.hpp"

using namespace game::network;

// Test: NetworkData creation
TEST(NetworkDataTest, Creation) {
    Packet packet(0x01);
    packet << 42;
    
    Endpoint endpoint(asio::ip::udp::v4(), 4242);
    NetworkData data(packet, endpoint);
    
    EXPECT_EQ(data.getPacket().getOpcode(), 0x01);
    EXPECT_EQ(data.getEndpoint().getPort(), 4242);
}

// Test: NetworkData get packet
TEST(NetworkDataTest, GetPacket) {
    Packet packet(0x05);
    packet << 100;
    
    Endpoint endpoint(asio::ip::udp::v4(), 8080);
    NetworkData data(packet, endpoint);
    
    Packet retrieved = data.getPacket();
    int value;
    retrieved >> value;
    
    EXPECT_EQ(value, 100);
}

// Test: NetworkData get endpoint
TEST(NetworkDataTest, GetEndpoint) {
    Packet packet(0x01);
    Endpoint endpoint(asio::ip::udp::v4(), 9999);
    
    NetworkData data(packet, endpoint);
    
    EXPECT_EQ(data.getEndpoint().getPort(), 9999);
}
