/*
** EPITECH PROJECT, 2025
** R-Type Tests
** File description:
** Pack/Unpack Tests
*/

#include <gtest/gtest.h>
#include <asio.hpp>
#include "network/Endpoint.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "events/EventOrigin.hpp"
#include "events/Pack.hpp"
#include "events/Unpack.hpp"

using namespace rtype::events;
using namespace game::network;

// Test: Pack and unpack PingEvent
TEST(PackUnpackTest, PingEventRoundTrip) {
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    PingEvent originalEvent(EventOrigin::LOCAL, endpoint, 123);
    
    NetworkData networkData = packPingEvent(originalEvent);
    
    PingEvent unpackedEvent = unpackPingEvent(networkData);
    
    EXPECT_EQ(unpackedEvent.getMS(), originalEvent.getMS());
}

// Test: Pack and unpack PongEvent
TEST(PackUnpackTest, PongEventRoundTrip) {
    asio::io_context io;
    asio::ip::udp::endpoint asioEndpoint(asio::ip::address::from_string("127.0.0.1"), 8080);
    Endpoint endpoint(asioEndpoint);
    PongEvent originalEvent(EventOrigin::NETWORK, endpoint, 456);
    
    NetworkData networkData = packPongEvent(originalEvent);
    
    PongEvent unpackedEvent = unpackPongEvent(networkData);
    
    EXPECT_EQ(unpackedEvent.getMS(), originalEvent.getMS());
}

// Test: Pack and unpack SpawnEvent
TEST(PackUnpackTest, SpawnEventRoundTrip) {
    SpawnEvent originalEvent(EventOrigin::NETWORK, 42, 2, 100.5f, 200.5f);
    
    NetworkData networkData = packSpawnEvent(originalEvent);
    
    SpawnEvent unpackedEvent = unpackSpawnEvent(networkData);
    
    EXPECT_EQ(unpackedEvent.getNetworkId(), originalEvent.getNetworkId());
    EXPECT_EQ(unpackedEvent.getID(), originalEvent.getID());
    EXPECT_FLOAT_EQ(unpackedEvent.getPosition().getX(), originalEvent.getPosition().getX());
    EXPECT_FLOAT_EQ(unpackedEvent.getPosition().getY(), originalEvent.getPosition().getY());
}
