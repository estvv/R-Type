/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ANetworkHandler
*/

#pragma once

#include <deque>
#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"

#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/Resolver.hpp"
#include "network/UDPSocket.hpp"

namespace game::network::handlers
{
    /**
     * @brief Timeout for packet retransmission in milliseconds
     */
    constexpr uint64_t PACKET_RETRY_TIMEOUT_MS = 200;

    /**
     * @brief Structure representing a pending reliable packet
     */
    struct PendingPacket
    {
        public:
            Packet packet;
            std::chrono::steady_clock::time_point lastSentTime;
    };

    /**
     * @brief Abstract Network Handler class
     *
     * @tparam BufferSize Size of the receive buffer
     */
    template <uint16_t BufferSize>
    class ANetworkHandler
    {
        public:
            /**
             * @brief Construct a new ANetworkHandler object
             *
             * @param port Port to bind the socket to
             */
            ANetworkHandler(unsigned short port);

            /**
             * @brief Construct a new ANetworkHandler object
             *
             * @param host Host to connect to
             * @param port Port to connect to
             */
            ANetworkHandler(const std::string &host, const std::string &port);

            /**
             * @brief Delete copy constructor
             */
            ANetworkHandler(const ANetworkHandler &) = delete;

            /**
             * @brief Default move constructor
             */
            ANetworkHandler(ANetworkHandler &&) = default;

            /**
             * @brief Destroy the ANetworkHandler object
             *
             */
            ~ANetworkHandler() = default;

            /**
             * @brief Send a packet to a specific endpoint
             *
             * @param packet Packet to send
             * @param endpoint Endpoint to send the packet to
             */
            auto hasMessages(void) const -> bool;

            /**
             * @brief Pop a message from the incoming packet queue
             *
             * @return NetworkData The popped message
             */
            auto popMessage(void) -> NetworkData;

        protected:
            /**
             * @brief Start the IO context loop
             */
            Context _ioContext;

            /**
             * @brief UDP Socket used for communication
             */
            UDPSocket _socket;

            /**
             * @brief Thread running the IO context
             */
            engine::utils::Thread _ioThread;

            /**
             * @brief Mutex protecting the incoming packet queue
             */
            mutable engine::utils::Mutex _queueMutex;

            /**
             * @brief Queue of incoming packets
             */
            std::deque<NetworkData> _incomingPackets;

            /**
             * @brief Receive buffer
             */
            std::array<uint8_t, BufferSize> _recvBuffer;
    };
}

#include "network/handlers/ANetworkHandler.tpp"
