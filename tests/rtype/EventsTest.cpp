/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Events Tests
*/

#include "events/Events.hpp"
#include <asio.hpp>
#include <gtest/gtest.h>
#include "components/Position.hpp"
#include "enums/EventOrigin.hpp"
#include "network/Endpoint.hpp"

using namespace rtype::events;
using namespace game::network;

// Test: PingEvent creation
TEST(PingEventTest, Creation)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    NetworkPingEvent event(rtype::enums::EventOrigin::LOCAL, endpoint, 123);

    EXPECT_EQ(event.getValue(), 123);
}

// Test: PongEvent creation
TEST(PongEventTest, Creation)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    NetworkPongEvent event(rtype::enums::EventOrigin::NETWORK, endpoint, 100);

    EXPECT_EQ(event.getValue(), 100);
}

// Test: SpawnEvent creation
TEST(SpawnEventTest, Creation)
{
    EntitySpawnEvent event(rtype::enums::EventOrigin::NETWORK, 42, 100, 150, 200, 0, 0);

    EXPECT_EQ(event.getNetworkId(), 42);
    EXPECT_EQ(event.getRef(), 100);
    EXPECT_FLOAT_EQ(event.getPosition().getX(), 150);
    EXPECT_FLOAT_EQ(event.getPosition().getY(), 200);
    EXPECT_FLOAT_EQ(event.getVelocity().getX(), 0);
    EXPECT_FLOAT_EQ(event.getVelocity().getY(), 0);
}
