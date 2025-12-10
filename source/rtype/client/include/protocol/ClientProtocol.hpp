/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>

#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"

#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "protocol/GameProtocol.hpp"

#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/Pack.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "events/Unpack.hpp"

namespace client::protocol
{
    using NetworkData = game::network::NetworkData;
    using Handler = game::network::handlers::ClientHandler;
    using Packet = game::network::Packet;

    /**
     * @brief Send a PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Handle a received PONG command
     *
     * @param data The network data
     */
    auto handleReceivedPong(const rtype::events::PongEvent &event) -> void;

    /**
     * @brief Send a CONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendConnect(const std::shared_ptr<Handler> &client, const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Handle a received ACK_CONNECT command
     */
    auto handleReceivedAckConnect(void) -> void;

    /**
     * @brief Send a DISCONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendDisconnect(const std::shared_ptr<Handler> &client) -> void;

    /**
     * @brief Handle a received DISCONNECT command
     *
     * @param data The network data
     */
    auto handleReceivedDisconnect(void) -> void;

    auto handleReceivedSpawnEntity(const rtype::events::SpawnEvent &event) -> void;

    /**
     * @brief Handle a received Move Entity command
     *
     * @param event Event data containing move entity data
     */
    auto handleReceivedMoveEntity(const rtype::events::MoveEntityEvent &event) -> void;
}
