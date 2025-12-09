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
#include "network/handlers/ServerHandler.hpp"
#include "protocol/GameProtocol.hpp"

#include "events/Pack.hpp"

#include "events/AckConnectEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

namespace server::protocol
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief Handle a received PING command
     *
     * @param data The network data
     */
    auto handleReceivedPing(const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Send a PONG command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendPong(const std::shared_ptr<Handler> &server, const rtype::events::PongEvent &event) -> void;

    /**
     * @brief Handle a received CONNECT command
     *
     * @param data The network data
     */
    auto handleReceiveConnect(const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Send an ACK_CONNECT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendAckConnect(const std::shared_ptr<Handler> &server, const rtype::events::AckConnectEvent &event) -> void;

    /**
     * @brief Handle a received DISCONNECT command
     *
     * @param data The network data
     */
    auto handleReceiveDisconnect(const rtype::events::DisconnectEvent &event) -> void;

    /**
     * @brief Send a DISCONNECT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::DisconnectEvent &event) -> void;

    /**
     * @brief Send a SPAWN_ENTITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEvent &event) -> void;
}
