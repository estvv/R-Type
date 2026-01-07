/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client
*/

#pragma once

#include <asio.hpp>
#include <deque>
#include <mutex>
#include <thread>
#include <chrono>

#include "logger/Logger.hpp"

#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/Resolver.hpp"
#include "network/UDPSocket.hpp"

#include "network/handlers/ANetworkHandler.hpp"

namespace game::network::handlers
{
    /**
     * @brief Size of the client recv buffer
     */
    constexpr uint16_t CLIENT_RECV_BUFFER_SIZE = 1024;

    /**
     * @brief UDP Client for R-Type
     */
    class ClientHandler : public ANetworkHandler<CLIENT_RECV_BUFFER_SIZE>
    {
        public:
            /**
             * @brief Construct a new Client object
             * @param host Host address (e.g. "127.0.0.1")
             * @param port Port number (e.g. "4242")
             */
            ClientHandler(const std::string &host, const std::string &port);

            /**
             * @brief Destroy the Client object
             */
            ~ClientHandler();

            auto getServerEndpoint(void) const -> const Endpoint &;
            auto getClientEndpoint(void) const -> const Endpoint &;

            /**
             * @brief Send a packet to the server
             * @param packet Packet to send
             */
            auto sendTo(const Packet &packet, const Endpoint &e = Endpoint(), const std::function<void()> &onSent = nullptr) -> void;

            /**
             * @brief Send network data to the server
             * @param data Network data to send
             */
            auto sendTo(const NetworkData &data, const std::function<void()> &onSent = nullptr) -> void;

        private:
            /**
             * @brief Asynchronous receive loop
             */
            auto _startReceive(void) -> void;

            /**
             * @brief Process ACK from server
             */
            auto _processAck(const Packet &packet) -> void;

            /**
             * @brief Check if packet is a duplicate and update sequence
             */
            auto _handleSequence(const Packet &packet) -> bool;

            /**
             * @brief Periodically resend pending reliable packets
             */
            auto _resendPackets(void) -> void;

            /**
             * @brief Endpoint of the server
             */
            Endpoint _senderEndpoint;

            /**
             * @brief Endpoint of the server
             */
            Endpoint _serverEndpoint;

            /**
             * @brief Current sequence ID to send
             */
            uint32_t _currentSequenceId{0};

            /**
             * @brief Last sequence ID received from server
             */
            uint32_t _lastReceivedSequenceId{0};

            /**
             * @brief Bitfield of received packets from server
             */
            uint32_t _receivedBitfield{0};

            /**
             * @brief List of pending reliable packets
             */
            std::vector<PendingPacket> _pendingPackets;

            /**
             * @brief Timer for packet retransmission
             */
            asio::steady_timer _resendTimer;
    };
}
