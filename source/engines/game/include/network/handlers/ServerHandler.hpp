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
     * @brief Size of the server recv buffer
     */
    constexpr uint16_t SERVER_RECV_BUFFER_SIZE = 1024;

    /**
     * @brief Structure representing a connected client
     */
    struct Client
    {
        public:
            Endpoint endpoint;
            std::string username;
            uint32_t currentSequenceId{0};
            uint32_t lastReceivedSequenceId{0};
            uint32_t receivedBitfield{0};
            std::vector<PendingPacket> pendingPackets;
    };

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

            /**
             * @brief Destroy the Server object
             */
            ~ServerHandler();

            ServerHandler(const ServerHandler &) = delete;
            ServerHandler(ServerHandler &&) = delete;

            /**
             * @brief Send a packet to a specific client
             * @param packet Packet to send
             * @param endpoint Target client
             */
            auto sendTo(const Packet &packet, const Endpoint &endpoint) -> void;

            /**
             * @brief Send a packet to a specific client by ID
             * @param packet Packet to send
             * @param id Target client ID
             */
            auto sendTo(const Packet &packet, uint32_t id) -> void;

            /**
             * @brief Send a packet to a specific client
             * @param data Network data containing packet and endpoint
             */
            auto sendTo(const NetworkData &data) -> void;

            /**
             * @brief Broadcast a packet to all known clients
             * @param packet Packet to broadcast
             */
            auto broadcast(const Packet &packet) -> void;

            /**
             * @brief Remove a client from the known clients list
             * @param endpoint Endpoint of the client to remove
             */
            auto removeClient(const Endpoint &endpoint) -> void;

            /**
             * @brief Remove a client from the known clients list by ID
             * @param id ID of the client to remove
             */
            auto removeClient(uint32_t id) -> void;

            /**
             * @brief Add a client to the registry with an ID and username
             * @param id The client's Network ID
             * @param endpoint The client's endpoint
             * @param username The client's username
             */
            auto addClient(uint32_t id, const Endpoint &endpoint, const std::string &username) -> void;

            /**
             * @brief Get the client endpoint from its ID
             * @param id The client's Network ID
             * @return The client's endpoint
             */
            auto getClientEndpoint(uint32_t id) -> Endpoint;

            /**
             * @brief Get the client ID from its endpoint
             * @param endpoint The client's endpoint
             * @return The client's Network ID
             */
            auto getClientNetworkID(const Endpoint &endpoint) -> uint32_t;

            /**
             * @brief Get the client username from its ID
             * @param id The client's Network ID
             * @return The client's username
             */
            auto getClientUsername(uint32_t id) -> std::string;

        private:
            /**
             * @brief Asynchronous receive loop
             */
            auto _startReceive(void) -> void;

            /**
             * @brief Process ACK for a client
             */
            auto _processAck(Client &client, const Packet &packet) -> void;

            /**
             * @brief Check if packet is a duplicate and update sequence
             */
            auto _handleSequence(Client &client, const Packet &packet) -> bool;

            /**
             * @brief Handle a received packet
             */
            auto _handlePacket(const Packet &packet) -> void;

            /**
             * @brief Periodically resend pending reliable packets
             */
            auto _resendPackets(void) -> void;

            /**
             * @brief Endpoint of the remote client
             */
            Endpoint _remoteEndpoint;

            /**
             * @brief Map of known clients (ID -> Client Info)
             */
            std::unordered_map<uint32_t, Client> _clients;

            /**
             * @brief Timer for packet retransmission
             */
            asio::steady_timer _resendTimer;
    };
}
