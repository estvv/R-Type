/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#pragma once

#include <asio.hpp>
#include <deque>
#include <set>
#include <cstdint>
#include <array>
#include <iostream>

#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"
#include "network/Packet.hpp"
#include "network/Endpoint.hpp"
#include "network/Context.hpp"
#include "network/UDPSocket.hpp"
#include "network/ClientMessage.hpp"
#include "logger/Logger.hpp"

namespace network
{
    /**
     * @brief Size of the server recv buffer
     */
    constexpr uint16_t SERVER_RECV_BUFFER_SIZE = 1024;

    /**
     * @brief UDP Server for R-Type
     */
    class Server
    {
        public:
            /**
             * @brief Construct a new Server object
             * @param port Port to listen on
             */
            Server(unsigned short port);

            ~Server();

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

            /**
             * @brief Check if messages are available
             */
            [[nodiscard]] auto hasMessages(void) -> bool;

            /**
             * @brief Pop the oldest message
             */
            auto popMessage(void) -> ClientMessage;

        private:
            auto _startReceive(void) -> void;

            Context _ioContext;
            UDPSocket _socket;
            Endpoint _remoteEndpoint;
            utils::Thread _ioThread;
            std::array<uint8_t, SERVER_RECV_BUFFER_SIZE> _recvBuffer;

            std::set<Endpoint> _clients;

            std::deque<ClientMessage> _incomingPackets;
            utils::Mutex _queueMutex;
    };
}
