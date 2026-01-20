/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerHandler
*/

#pragma once

#include <array>
#include <asio.hpp>
#include <chrono>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

#include "logger/Logger.hpp"
#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/Packet.hpp"
#include "network/UDPSocket.hpp"
#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"

#include "network/handlers/ANetworkHandler.hpp"

namespace game::network::handlers
{
    /**
     * @brief Timeout in seconds before a client is considered disconnected
     */
    constexpr uint8_t CLIENT_TIMEOUT_SECONDS = 10;

    /**
     * @brief Maximum number of garbage packets before banning a client
     */
    constexpr size_t MAX_GARBAGE_PACKETS = 100;

    /**
     * @brief Structure representing a connected client
     */
    struct Client
    {
        public:
            Endpoint endpoint;
            std::string username;
            std::chrono::steady_clock::time_point lastActivity;
    };

    /**
     * @brief UDP Server for R-Type
     */
    class ServerHandler : public ANetworkHandler<PACKET_MAX_SIZE>
    {
        public:
            /**
             * @brief Construct a new Server object
             * @param port Port to listen on
             */
            ServerHandler(unsigned short port);

            /**
             * @brief Destroy the Server object
             */
            ~ServerHandler() override;

            ServerHandler(const ServerHandler &) = delete;
            ServerHandler(ServerHandler &&) = delete;

            /**
             * @brief Send a packet to a specific client
             * @param packet Packet to send
             * @param endpoint Target client
             */
            auto sendTo(const Packet &packet, const Endpoint &endpoint) -> void override;

            /**
             * @brief Send a packet to a specific client by ID
             * @param packet Packet to send
             * @param id Target client ID
             */
            virtual auto sendTo(const Packet &packet, uint32_t id) -> void;

            /**
             * @brief Send a packet to a specific client
             * @param data Network data containing packet and endpoint
             */
            virtual auto sendTo(const NetworkData &data) -> void;

            /**
             * @brief Broadcast a packet to all known clients
             * @param packet Packet to broadcast
             */
            virtual auto broadcast(const Packet &packet) -> void;

            /**
             * @brief Remove a client from the known clients list
             * @param endpoint Endpoint of the client to remove
             */
            virtual auto removeClient(const Endpoint &endpoint) -> void;

            /**
             * @brief Remove a client from the known clients list by ID
             * @param id ID of the client to remove
             */
            virtual auto removeClient(uint32_t id) -> void;

            /**
             * @brief Add a client to the registry with an ID and username
             * @param id The client's Network ID
             * @param endpoint The client's endpoint
             * @param username The client's username
             */
            virtual auto addClient(uint32_t id, const Endpoint &endpoint, const std::string &username) -> void;

            /**
             * @brief Get the client endpoint from its ID
             * @param id The client's Network ID
             * @return The client's endpoint
             */
            virtual auto getClientEndpoint(uint32_t id) -> Endpoint;

            /**
             * @brief Get the client ID from its endpoint
             * @param endpoint The client's endpoint
             * @return The client's Network ID
             */
            virtual auto getClientNetworkID(const Endpoint &endpoint) -> uint32_t;

            /**
             * @brief Get the client username from its ID
             * @param id The client's Network ID
             * @return The client's username
             */
            virtual auto getClientUsername(uint32_t id) -> std::string;

            /**
             * @brief Check for inactive clients and remove them
             * @return Vector of endpoints of timed out clients
             */
            auto checkTimeouts(void) -> std::vector<Endpoint>;

            /**
             * @brief Get the RTT of a specific client
             * @param id The client's Network ID
             * @return double The RTT in milliseconds
             */
            virtual auto getRTT(uint32_t id) -> double;

        protected:
            /**
             * @brief Construct a new Server object with a reference to a context
             * @param context The context to use
             */
            ServerHandler(Context &context);

        private:
            /**
             * @brief Asynchronous receive loop
             */
            auto _startReceive(void) -> void;

            /**
             * @brief Handle a received packet
             */
            auto _handlePacket(const Packet &packet) -> void;

            /**
             * @brief Endpoint of the remote client
             */
            Endpoint _remoteEndpoint;

            /**
             * @brief Map of known clients (ID -> Client Info)
             */
            std::unordered_map<uint32_t, Client> _clients;

            /**
             * @brief Map of suspicious clients (Endpoint -> Bad Packet Count)
             */
            std::map<Endpoint, std::size_t> _suspiciousClients;
    };
}
