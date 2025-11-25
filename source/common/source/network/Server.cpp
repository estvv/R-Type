/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#include "network/Server.hpp"

namespace network
{
    Server::Server(unsigned short port) :
        _socket(_ioContext, Endpoint(asio::ip::udp::v4(), port)), _recvBuffer{}
    {
        this->_startReceive();
        this->_ioThread.start([this]() {
            this->_ioContext.run();
        });
    }

    Server::~Server()
    {
        this->_ioContext.stop();
        this->_ioThread.stop();
    }

    auto Server::sendTo(const Packet &packet, const Endpoint &endpoint) -> void
    {
        auto buffer = packet.serialize();

        this->_socket.asyncSendTo(packet, endpoint, [](const std::error_code &error, std::size_t) {
            if (error) {
                std::cerr << "Server send error: " << error.message() << "\n";
            }
        });
    }

    auto Server::broadcast(const Packet &packet) -> void
    {
        for (const auto &client : this->_clients) {
            sendTo(packet, client);
        }
    }

    auto Server::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) {
            if (!error) {
                try {
                    // Register client if new (Simple connection handling)
                    this->_clients.insert(this->_remoteEndpoint);

                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    std::lock_guard<std::mutex> lock(this->_queueMutex.getInstance());

                    this->_incomingPackets.push_back(ClientMessage(packet, this->_remoteEndpoint));
                } catch (const std::exception &e) {
                    logger::Logger::error("Server receive invalid packet: " + logger::Logger::coloring(e.what(), MY_RED));
                }
                this->_startReceive();
            }
        });
    }

    auto Server::hasMessages(void) -> bool
    {
        std::lock_guard<std::mutex> lock(this->_queueMutex.getInstance());

        return !this->_incomingPackets.empty();
    }

    auto Server::popMessage(void) -> ClientMessage
    {
        std::lock_guard<std::mutex> lock(this->_queueMutex.getInstance());

        if (this->_incomingPackets.empty()) {
            throw std::runtime_error("Queue empty");
        }

        ClientMessage msg = this->_incomingPackets.front();

        this->_incomingPackets.pop_front();
        return msg;
    }
}
