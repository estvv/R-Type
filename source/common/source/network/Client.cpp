/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Client
*/

#include "network/Client.hpp"
#include <iostream>

namespace network
{
    Client::Client(const std::string &host, const std::string &port) :
        _socket(_ioContext), _recvBuffer{}
    {
        asio::ip::udp::resolver resolver(_ioContext);
        _serverEndpoint = *resolver.resolve(asio::ip::udp::v4(), host, port).begin();

        _socket.open(asio::ip::udp::v4());

        // Start IO thread
        _startReceive();
        _ioThread = std::thread([this]() { _ioContext.run(); });
    }

    Client::~Client()
    {
        if (_socket.is_open()) {
            _socket.close();
        }
        _ioContext.stop();
        if (_ioThread.joinable()) {
            _ioThread.join();
        }
    }

    auto Client::send(const Packet &packet) -> void
    {
        auto buffer = packet.serialize();
        _socket.async_send_to(asio::buffer(buffer), _serverEndpoint, [](const std::error_code &error, std::size_t /*bytes_transferred*/) {
            if (error) {
                std::cerr << "Send failed: " << error.message() << "\n";
            }
        });
    }

    auto Client::_startReceive(void) -> void
    {
        _socket.async_receive_from(asio::buffer(_recvBuffer), _senderEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) {
            if (!error) {
                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _incomingPackets.push_back(packet);
                } catch (const std::exception &e) {
                    std::cerr << "Client receive error: " << e.what() << "\n";
                }
                _startReceive();
            }
        });
    }

    auto Client::hasMessages(void) -> bool
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        return !_incomingPackets.empty();
    }

    auto Client::popMessage(void) -> Packet
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        if (_incomingPackets.empty()) {
            throw std::runtime_error("No messages in queue");
        }
        Packet p = _incomingPackets.front();
        _incomingPackets.pop_front();
        return p;
    }
}
