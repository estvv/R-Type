/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Client
*/

#pragma once

#include <asio.hpp>
#include <chrono>
#include <deque>
#include <mutex>
#include <thread>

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
     * @brief Interval in milliseconds to send keep-alive packets
     */
    constexpr uint16_t KEEP_ALIVE_TIMEOUT_MS = 200;

    /**
     * @brief UDP Client for R-Type
     */
    class ClientHandler final : public ANetworkHandler<PACKET_MAX_SIZE>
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
            ~ClientHandler() override;

            /**
             * @brief Get the Server Endpoint object
             * @return const Endpoint& The server endpoint
             */
            auto getServerEndpoint(void) const -> const Endpoint &;

            /**
             * @brief Get the Client Endpoint object
             * @return const Endpoint& The client endpoint
             */
            auto getClientEndpoint(void) const -> const Endpoint &;

            /**
             * @brief Send a packet to the server
             * @param packet Packet to send
             */
            auto sendTo(const Packet &packet, const Endpoint &e = Endpoint(), const std::function<void()> &onSent = nullptr) -> void;

            /**
             * @brief Send a packet to a specific endpoint (Override for ANetworkHandler)
             * @param packet Packet to send
             * @param endpoint Endpoint to send the packet to
             */
            auto sendTo(const Packet &packet, const Endpoint &endpoint) -> void override;

            /**
             * @brief Send network data to the server
             * @param data Network data to send
             */
            auto sendTo(const NetworkData &data, const std::function<void()> &onSent = nullptr) -> void;

            /**
             * @brief Get the last packet sent time
             * @return std::chrono::steady_clock::time_point The last packet sent time
             */
            auto getLastPacketSentTime(void) const -> std::chrono::steady_clock::time_point;

            /**
             * @brief Reset the connection state (reliability layer)
             */
            auto resetConnection(void) -> void;

            /**
             * @brief Get the RTT to the server
             * @return double The RTT in milliseconds
             */
            auto getRTT(void) -> double;

        private:
            /**
             * @brief Asynchronous receive loop
             */
            auto _startReceive(void) -> void;

            /**
             * @brief Endpoint of the server
             */
            Endpoint _senderEndpoint;

            /**
             * @brief Endpoint of the server
             */
            Endpoint _serverEndpoint;

            /**
             * @brief Last packet sent time
             */
            std::chrono::steady_clock::time_point _lastPacketSentTime;
    };
}
