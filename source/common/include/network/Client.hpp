/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Client
*/

#pragma once

#include <asio.hpp>
#include <deque>
#include <mutex>
#include <thread>
#include "network/Packet.hpp"

namespace network
{
    /**
     * @brief Size of the client recv buffer
     */
    constexpr uint16_t CLIENT_RECV_BUFFER_SIZE = 1024;

    /**
     * @brief UDP Client for R-Type
     */
    class Client
    {
        public:
            /**
             * @brief Construct a new Client object
             * @param host Host address (e.g. "127.0.0.1")
             * @param port Port number (e.g. "4242")
             */
            Client(const std::string &host, const std::string &port);

            ~Client();

            /**
             * @brief Send a packet to the server
             * @param packet Packet to send
             */
            auto send(const Packet &packet) -> void;

            /**
             * @brief Check if there are packets in the incoming queue
             * @return true if packets are available
             */
            [[nodiscard]] auto hasMessages(void) -> bool;

            /**
             * @brief Pop the oldest received packet
             * @return Packet The packet
             */
            auto popMessage(void) -> Packet;

        private:
            /**
             * @brief Asynchronous receive loop
             */
            auto _startReceive(void) -> void;

            asio::io_context        _ioContext;
            asio::ip::udp::socket   _socket;
            asio::ip::udp::endpoint _serverEndpoint;
            asio::ip::udp::endpoint _senderEndpoint; // Temp storage for receive

            std::thread                                  _ioThread;
            std::array<uint8_t, CLIENT_RECV_BUFFER_SIZE> _recvBuffer;

            // Thread-safe queue for received packets
            std::deque<Packet> _incomingPackets;
            std::mutex         _queueMutex;
    };
}
