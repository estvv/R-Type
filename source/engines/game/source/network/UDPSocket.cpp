/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UDPSocket
*/

#include "network/UDPSocket.hpp"

namespace game::network
{
    UDPSocket::UDPSocket(Context &context) :
        _socket(context.getInstance())
    {
    }

    UDPSocket::UDPSocket(Context &context, const Endpoint &endpoint) :
        _socket(context.getInstance(), endpoint.getInstance())
    {
    }

    auto UDPSocket::open(asio::ip::udp protocol) -> void
    {
        this->_socket.open(protocol);
    }

    auto UDPSocket::bind(unsigned short port) -> void
    {
        Endpoint endpoint(asio::ip::udp::v4(), port);

        this->_socket.open(asio::ip::udp::v4());
        this->_socket.bind(endpoint.getInstance());
    }

    auto UDPSocket::close(void) -> void
    {
        if (this->_socket.is_open()) {
            this->_socket.close();
        }
    }

    auto UDPSocket::asyncSendTo(const Packet &packet, const Endpoint &recipient, const std::function<void(const std::error_code &, std::size_t)> &callback) -> void
    {
        auto data = std::make_shared<std::vector<uint8_t>>(packet.serialize());

        asio::post(this->_socket.get_executor(), [this, data, recipient, callback]() -> void {
            this->_socket.async_send_to(asio::buffer(*data), recipient.getInstance(), [data, callback](const std::error_code &ec, std::size_t bytes) -> void {
                if (callback) {
                    callback(ec, bytes);
                }
            });
        });
    }

    auto UDPSocket::asyncReceiveFrom(asio::mutable_buffer buffer, Endpoint &senderEndpoint, std::function<void(const std::error_code &, std::size_t)> callback) -> void
    {
        this->_socket.async_receive_from(buffer, senderEndpoint.getInstance(), callback);
    }
}
