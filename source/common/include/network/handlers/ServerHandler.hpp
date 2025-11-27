/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerHandler
*/

#pragma once

#include <array>
#include <asio.hpp>
#include <cstdint>
#include <deque>
#include <iostream>
#include <set>

#include "logger/Logger.hpp"
#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/Packet.hpp"
#include "network/UDPSocket.hpp"
#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"

#include "network/handlers/ANetworkHandler.hpp"

namespace network::handlers
{
    /**
     * @brief Size of the server recv buffer
     */
    constexpr uint16_t SERVER_RECV_BUFFER_SIZE = 1024;

    /**
     * @brief UDP Server for R-Type
     */
    class ServerHandler : public ANetworkHandler<SERVER_RECV_BUFFER_SIZE>
    {
        public:
            /**
             * @brief Construct a new Server object
             * @param port Port to listen on
             */
            ServerHandler(unsigned short port);

            ~ServerHandler();

            /**
             * @brief Send a packet to a specific client
             * @param packet Packet to send
             * @param endpoint Target client
             */
            auto sendTo(const Packet &packet, const Endpoint &endpoint) -> void;

            /**
             * @brief Broadcast a packet to all known clients
             * @param packet Packet to broadcast
             */
            auto broadcast(const Packet &packet) -> void;

        private:
            auto _startReceive(void) -> void;

            Endpoint           _remoteEndpoint;
            std::set<Endpoint> _clients;
    };
}
