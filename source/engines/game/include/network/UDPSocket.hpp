/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UDPSocket
*/

#pragma once

#include <asio.hpp>
#include <functional>
#include <vector>
#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/Packet.hpp"

namespace game::network
{
    /**
     * @brief Class representing a UDP socket for asynchronous communication
     */
    class UDPSocket
    {
        public:
            /**
             * @brief Construct a new UDPSocket object
             *
             * @param context The network context
             */
            UDPSocket(Context &context);

            /**
             * @brief Construct a new UDPSocket object and bind it to an endpoint
             *
             * @param context The network context
             * @param endpoint The endpoint to bind the socket to
             */
            UDPSocket(Context &context, const Endpoint &endpoint);

            /**
             * @brief Destroy the UDPSocket object
             */
            ~UDPSocket() = default;

            /**
             * @brief Open the socket with the specified protocol
             *
             * @param protocol The protocol (e.g., asio::ip::udp)
             */
            auto open(asio::ip::udp protocol) -> void;

            /**
             * @brief Bind the socket to a specific port
             *
             * @param port The port number to bind to
             */
            auto bind(unsigned short port) -> void;

            /**
             * @brief Close the socket
             */
            auto close(void) -> void;

            /**
             * @brief Asynchronously send a packet to a recipient endpoint
             *
             * @param packet The packet to send
             * @param recipient The recipient endpoint
             * @param callback The callback function to invoke upon completion
             */
            auto asyncSendTo(const Packet &packet, const Endpoint &recipient, const std::function<void(const std::error_code &, std::size_t)> &callback) -> void;

            /**
             * @brief Asynchronously receive data into a buffer from any sender
             *
             * @param buffer The buffer to store received data
             * @param senderEndpoint The endpoint of the sender
             * @param callback The callback function to invoke upon completion
             */
            auto asyncReceiveFrom(asio::mutable_buffer buffer, Endpoint &senderEndpoint, std::function<void(const std::error_code &, std::size_t)> callback) -> void;

        private:
            /**
             * @brief The ASIO UDP socket instance
             */
            asio::ip::udp::socket _socket;
    };
}
