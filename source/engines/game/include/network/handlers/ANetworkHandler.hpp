/*
** EPITECH PROJECT, 2026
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
#include "network/PacketBatcher.hpp"
#include "network/ReliabilityLayer.hpp"
#include "network/Resolver.hpp"
#include "network/UDPSocket.hpp"

namespace game::network::handlers
{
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
            virtual ~ANetworkHandler() = default;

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

            /**
             * @brief Send a packet to a specific endpoint
             *
             * @param packet Packet to send
             * @param endpoint Endpoint to send the packet to
             */
            virtual auto sendTo(const Packet &packet, const Endpoint &endpoint) -> void = 0; // NOLINT(portability-template-virtual-member-function)

            /**
             * @brief Get the Context object
             *
             * @return The Context object
             */
            auto getContext(void) -> Context &;

        protected:
            /**
             * @brief Start the reliability update loop
             */
            auto _startReliabilityLoop(void) -> void;

            /**
             * @brief Construct a new ANetworkHandler object with a reference to a context
             *
             * @param context The context to use
             */
            ANetworkHandler(Context &context);

            /**
             * @brief ASIO IO context
             */
            Context _ioContext;

            /**
             * @brief UDP Socket for network communication
             */
            UDPSocket _socket;

            /**
             * @brief Reliability layer for handling packet loss and ordering
             */
            ReliabilityLayer _reliabilityLayer;

            /**
             * @brief Timer for periodic reliability updates
             */
            asio::steady_timer _reliabilityTimer;

            /**
             * @brief Thread for running the ASIO IO context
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
