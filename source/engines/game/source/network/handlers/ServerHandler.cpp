/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#include "network/handlers/ServerHandler.hpp"

namespace game::network::handlers
{
    ServerHandler::ServerHandler(unsigned short port) :
        ANetworkHandler(port)
    {
        this->_startReceive();
        this->_ioThread.start([this]() -> void {
            this->_ioContext.run();
        });
    }

    ServerHandler::~ServerHandler()
    {
        this->_socket.close();
        this->_ioContext.stop();
        this->_ioThread.stop();
    }

    auto ServerHandler::sendTo(const Packet &packet, const Endpoint &endpoint) -> void
    {
        this->_socket.asyncSendTo(packet, endpoint, [](const std::error_code &error, std::size_t) -> void {
            if (error) {
                engine::logger::Logger::error("Server send error: " + engine::logger::Logger::coloring(error.message(), MY_RED));
            }
        });
    }

    auto ServerHandler::sendTo(const NetworkData &data) -> void
    {
        sendTo(data.getPacket(), data.getEndpoint());
    }

    auto ServerHandler::broadcast(const Packet &packet) -> void
    {
        for (const auto &client : this->_clients) {
            sendTo(packet, client);
        }
    }

    auto ServerHandler::removeClient(const Endpoint &endpoint) -> void
    {
        if (this->_clients.find(endpoint) != this->_clients.end()) {
            this->_clients.erase(endpoint);
            engine::logger::Logger::info("Client removed from registry: " + endpoint.getAddress() + ":" + std::to_string(endpoint.getPort()));
        }
    }

    auto ServerHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                try {
                    // Register client if new (Simple connection handling)
                    this->_clients.insert(this->_remoteEndpoint);

                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());

                    this->_incomingPackets.emplace_back(packet, this->_remoteEndpoint);
                } catch (const std::exception &e) {
                    engine::logger::Logger::error("Server receive invalid packet: " + engine::logger::Logger::coloring(e.what(), MY_RED));
                }
            } else {
                if (error != asio::error::operation_aborted && error != asio::error::connection_reset) {
                    engine::logger::Logger::warn("Server receive error: " + error.message());
                }
            }

            if (error != asio::error::operation_aborted) {
                this->_startReceive();
            }
        });
    }
}
