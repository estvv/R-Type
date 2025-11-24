/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Server
*/

#include "network/Server.hpp"
#include <iostream>

namespace network
{
    Server::Server(unsigned short port) :
        _socket(_ioContext, asio::ip::udp::endpoint(asio::ip::udp::v4(), port)), _recvBuffer{}
    {
        _startReceive();
        _ioThread = std::thread([this]() { _ioContext.run(); });
    }

    Server::~Server()
    {
        _ioContext.stop();
        if (_ioThread.joinable()) {
            _ioThread.join();
        }
    }

    auto Server::sendTo(const Packet &packet, const asio::ip::udp::endpoint &endpoint) -> void
    {
        auto buffer = packet.serialize();
        _socket.async_send_to(asio::buffer(buffer), endpoint, [](const std::error_code &error, std::size_t) {
            if (error) {
                std::cerr << "Server send error: " << error.message() << "\n";
            }
        });
    }

    auto Server::broadcast(const Packet &packet) -> void
    {
        for (const auto &client : _clients) {
            sendTo(packet, client);
        }
    }

    auto Server::_startReceive(void) -> void
    {
        _socket.async_receive_from(asio::buffer(_recvBuffer), _remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) {
            if (!error) {
                try {
                    // Register client if new (Simple connection handling)
                    _clients.insert(_remoteEndpoint);

                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _incomingPackets.push_back({packet, _remoteEndpoint});
                } catch (const std::exception &e) {
                    std::cerr << "Server receive invalid packet: " << e.what() << "\n";
                }
                _startReceive();
            }
        });
    }

    auto Server::hasMessages(void) -> bool
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        return !_incomingPackets.empty();
    }

    auto Server::popMessage(void) -> ClientMessage
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        if (_incomingPackets.empty()) {
            throw std::runtime_error("Queue empty");
        }
        ClientMessage msg = _incomingPackets.front();
        _incomingPackets.pop_front();
        return msg;
    }
}
