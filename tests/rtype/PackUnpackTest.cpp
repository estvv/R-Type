/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Pack/Unpack Tests
*/

#include "network/Pack.hpp"
#include <asio.hpp>
#include <gtest/gtest.h>
#include "enums/EventOrigin.hpp"
#include "network/Endpoint.hpp"
#include "network/Unpack.hpp"

using namespace rtype::events;
using namespace game::network;

// Test: Pack and unpack PingEvent
TEST(PackUnpackTest, PingEventRoundTrip)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    NetworkPingEvent originalEvent(rtype::enums::EventOrigin::LOCAL, endpoint, 123);

    NetworkData networkData = rtype::network::packNetworkPingEvent(originalEvent);

    NetworkPingEvent unpackedEvent = rtype::network::unpackNetworkPingEvent(networkData);

    EXPECT_EQ(unpackedEvent.getValue(), originalEvent.getValue());
}

// Test: Pack and unpack PongEvent
TEST(PackUnpackTest, PongEventRoundTrip)
{
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    NetworkPongEvent originalEvent(rtype::enums::EventOrigin::NETWORK, endpoint, 123);

    NetworkData networkData = rtype::network::packNetworkPongEvent(originalEvent);

    NetworkPongEvent unpackedEvent = rtype::network::unpackNetworkPongEvent(networkData);

    EXPECT_EQ(unpackedEvent.getValue(), originalEvent.getValue());
}

// Test: Pack and unpack SpawnEvent
TEST(PackUnpackTest, SpawnEventRoundTrip)
{
    EntitySpawnEvent originalEvent(rtype::enums::EventOrigin::NETWORK, 42, 2, 100, 200, 0, 0);

    NetworkData networkData = rtype::network::packEntitySpawnEvent(originalEvent);

    EntitySpawnEvent unpackedEvent = rtype::network::unpackEntitySpawnEvent(networkData);

    EXPECT_EQ(unpackedEvent.getNetworkId(), originalEvent.getNetworkId());
    EXPECT_EQ(unpackedEvent.getRef(), originalEvent.getRef());
    EXPECT_FLOAT_EQ(unpackedEvent.getPosition().getX(), originalEvent.getPosition().getX());
    EXPECT_FLOAT_EQ(unpackedEvent.getPosition().getY(), originalEvent.getPosition().getY());
    EXPECT_FLOAT_EQ(unpackedEvent.getVelocity().getX(), originalEvent.getVelocity().getX());
    EXPECT_FLOAT_EQ(unpackedEvent.getVelocity().getY(), originalEvent.getVelocity().getY());
}
