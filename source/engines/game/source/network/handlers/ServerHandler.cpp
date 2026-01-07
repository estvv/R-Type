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
        Packet p = packet;

        for (auto &client : this->_clients) {
            if (client.second.endpoint == endpoint) {
                p.setSequenceId(client.second.currentSequenceId);
                p.setAckId(client.second.lastReceivedSequenceId);
                p.setAckBitfield(client.second.receivedBitfield);
                client.second.currentSequenceId++;
                break;
            }
        }

        this->_socket.asyncSendTo(p, endpoint, [](const std::error_code &error, std::size_t) -> void {
            if (error) {
                engine::logger::Logger::error("Server send error: " + engine::logger::Logger::coloring(error.message(), MY_RED));
            }
        });
    }

    auto ServerHandler::sendTo(const Packet &packet, uint32_t id) -> void
    {
        if (this->_clients.find(id) != this->_clients.end()) {
            sendTo(packet, this->_clients[id].endpoint);
        } else {
            engine::logger::Logger::warn("Server: Client " + std::to_string(id) + " not found for sending packet.");
        }
    }

    auto ServerHandler::sendTo(const NetworkData &data) -> void
    {
        sendTo(data.getPacket(), data.getEndpoint());
    }

    auto ServerHandler::broadcast(const Packet &packet) -> void
    {
        for (const auto &client : this->_clients) {
            sendTo(packet, client.second.endpoint);
        }
    }

    auto ServerHandler::removeClient(const Endpoint &endpoint) -> void
    {
        for (auto it = this->_clients.begin(); it != this->_clients.end();) {
            if (it->second.endpoint == endpoint) {
                engine::logger::Logger::info("Client removed from registry: " + endpoint.getAddress() + ":" + std::to_string(endpoint.getPort()));
                it = this->_clients.erase(it);
            } else {
                it++;
            }
        }
    }

    auto ServerHandler::removeClient(uint32_t id) -> void
    {
        if (this->_clients.find(id) != this->_clients.end()) {
            Endpoint ep = this->_clients[id].endpoint;
            engine::logger::Logger::info("Client removed from registry (by ID): " + ep.getAddress() + ":" + std::to_string(ep.getPort()));
            this->_clients.erase(id);
        }
    }

    auto ServerHandler::addClient(uint32_t id, const Endpoint &endpoint, const std::string &username) -> void
    {
        this->_clients[id] = {.endpoint = endpoint, .username = username, .currentSequenceId = 0, .lastReceivedSequenceId = 0, .receivedBitfield = 0};
        engine::logger::Logger::info("Client added: " + username + " (" + endpoint.getAddress() + ":" + std::to_string(endpoint.getPort()) + ") with ID: " + std::to_string(id));
    }

    auto ServerHandler::getClientEndpoint(uint32_t id) -> Endpoint
    {
        return this->_clients.at(id).endpoint;
    }

    auto ServerHandler::getClientNetworkID(const Endpoint &endpoint) -> uint32_t
    {
        for (const auto &client : this->_clients) {
            if (client.second.endpoint == endpoint) {
                return client.first;
            }
        }
        throw std::runtime_error("Client not found for the given endpoint.");
    }

    auto ServerHandler::getClientUsername(uint32_t id) -> std::string
    {
        if (this->_clients.find(id) != this->_clients.end()) {
            return this->_clients.at(id).username;
        }
        return "Anonymous";
    }

    auto ServerHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    for (auto &client : this->_clients) {
                        if (client.second.endpoint == this->_remoteEndpoint) {
                            uint32_t seq = packet.getSequenceId();
                            if (seq > client.second.lastReceivedSequenceId) {
                                uint32_t diff = seq - client.second.lastReceivedSequenceId;
                                if (diff > 32) {
                                    client.second.receivedBitfield = 0;
                                } else {
                                    client.second.receivedBitfield <<= diff;
                                    client.second.receivedBitfield |= (1 << (diff - 1));
                                }
                                client.second.lastReceivedSequenceId = seq;
                            } else if (seq < client.second.lastReceivedSequenceId) {
                                uint32_t diff = client.second.lastReceivedSequenceId - seq;
                                if (diff <= 32) {
                                    client.second.receivedBitfield |= (1 << (diff - 1));
                                }
                            }
                            break;
                        }
                    }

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
