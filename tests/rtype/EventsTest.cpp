/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Events Tests
*/

#include <asio.hpp>
#include <gtest/gtest.h>
#include "components/Position.hpp"
#include "events/EventOrigin.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "network/Endpoint.hpp"

using namespace rtype::events;
using namespace rtype::components;
using namespace game::network;

// Test: PingEvent creation
TEST(PingEventTest, Creation)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    PingEvent event(EventOrigin::LOCAL, endpoint, 123);

    EXPECT_EQ(event.getMS(), 123);
}

// Test: PongEvent creation
TEST(PongEventTest, Creation)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    PongEvent event(EventOrigin::NETWORK, endpoint, 456);

    EXPECT_EQ(event.getMS(), 456);
}

// Test: SpawnEvent creation
TEST(SpawnEventTest, Creation)
{
    SpawnEvent event(EventOrigin::NETWORK, 42, 100, 150.0F, 200.0F);

    EXPECT_EQ(event.getNetworkId(), 42);
    EXPECT_EQ(event.getID(), 100);
    EXPECT_FLOAT_EQ(event.getPosition().getX(), 150.0F);
    EXPECT_FLOAT_EQ(event.getPosition().getY(), 200.0F);
}

// Test: SpawnEvent setters
TEST(SpawnEventTest, Setters)
{
    SpawnEvent event(EventOrigin::LOCAL, 1, 2, 3.0F, 4.0F);

    event.setNetworkId(10);
    event.setId(20);

    EXPECT_EQ(event.getNetworkId(), 10);
    EXPECT_EQ(event.getID(), 20);
}
