/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Server
*/

#pragma once

#include <asio.hpp>
#include <deque>
#include <mutex>
#include <set>
#include <thread>
#include "network/Packet.hpp"

namespace network
{
    /**
     * @brief Structure holding a packet and its source
     */
    struct ClientMessage
    {
            Packet                  packet;
            asio::ip::udp::endpoint endpoint;
    };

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
            explicit Server(unsigned short port);

            ~Server();

            /**
             * @brief Send a packet to a specific client
             * @param packet Packet to send
             * @param endpoint Target client
             */
            auto sendTo(const Packet &packet, const asio::ip::udp::endpoint &endpoint) -> void;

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

            asio::io_context                             _ioContext;
            asio::ip::udp::socket                        _socket;
            asio::ip::udp::endpoint                      _remoteEndpoint;
            std::thread                                  _ioThread;
            std::array<uint8_t, SERVER_RECV_BUFFER_SIZE> _recvBuffer;

            // Set of known clients (simplified connection handling)
            std::set<asio::ip::udp::endpoint> _clients;

            // Thread-safe incoming queue
            std::deque<ClientMessage> _incomingPackets;
            std::mutex                _queueMutex;
    };
}
