/*
** EPITECH PROJECT, 2025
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

namespace network
{
    class UDPSocket
    {
        public:
            UDPSocket(Context &context);
            UDPSocket(Context &context, const Endpoint &endpoint);

            ~UDPSocket() = default;

            auto open(asio::ip::udp protocol) -> void;

            auto bind(unsigned short port) -> void;

            auto close(void) -> void;

            auto asyncSendTo(const Packet &packet, const Endpoint &recipient, std::function<void(const std::error_code &, std::size_t)> callback) -> void;

            auto asyncReceiveFrom(asio::mutable_buffer buffer, Endpoint &senderEndpoint, std::function<void(const std::error_code &, std::size_t)> callback) -> void;

        private:
            asio::ip::udp::socket _socket;
    };
}
