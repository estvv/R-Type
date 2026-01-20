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

    ServerHandler::ServerHandler(Context &context) :
        ANetworkHandler(context)
    {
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
        this->_reliabilityLayer.sendReliablePacket(p, endpoint, [](const std::error_code &error, std::size_t) -> void {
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
                this->_reliabilityLayer.removePeer(endpoint);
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
            this->_reliabilityLayer.removePeer(ep);
            this->_clients.erase(id);
        }
    }

    auto ServerHandler::addClient(uint32_t id, const Endpoint &endpoint, const std::string &username) -> void
    {
        this->_clients[id] = {.endpoint = endpoint, .username = username, .lastActivity = std::chrono::steady_clock::now()};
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

    auto ServerHandler::_handlePacket(const Packet &packet) -> void
    {
        // engine::logger::Logger::debug("Server received packet from " + this->_remoteEndpoint.getAddress() + ":" + std::to_string(this->_remoteEndpoint.getPort()) +
        //                               " [Seq: " + std::to_string(packet.getSequenceId()) + ", Ack: " + std::to_string(packet.getAckId()) + "]");

        for (auto &[id, client] : this->_clients) {
            if (client.endpoint == this->_remoteEndpoint) {
                client.lastActivity = std::chrono::steady_clock::now();
                break;
            }
        }

        if (this->_reliabilityLayer.onPacketReceived(packet, this->_remoteEndpoint)) {
            if (packet.getOpcode() == game::network::BATCH_RESEND_OPCODE) {
                auto packets = ReliabilityLayer::unpackBatch(packet);
                for (auto &p : packets) {
                    if (this->_reliabilityLayer.onPacketReceived(p, this->_remoteEndpoint)) {
                        std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
                        this->_incomingPackets.emplace_back(p, this->_remoteEndpoint);
                    }
                }
            } else {
                std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
                this->_incomingPackets.emplace_back(packet, this->_remoteEndpoint);
            }
        } else {
            engine::logger::Logger::debug("Server ignored duplicate packet");
        }
    }

    auto ServerHandler::checkTimeouts(void) -> std::vector<Endpoint>
    {
        auto now = std::chrono::steady_clock::now();
        std::vector<Endpoint> timedOutEndpoints;

        for (const auto &client : this->_clients) {
            auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - client.second.lastActivity);
            if (duration.count() > CLIENT_TIMEOUT_SECONDS) {
                timedOutEndpoints.push_back(client.second.endpoint);
            }
        }

        return timedOutEndpoints;
    }

    auto ServerHandler::getRTT(uint32_t id) -> double
    {
        if (this->_clients.find(id) != this->_clients.end()) {
            return this->_reliabilityLayer.getRTT(this->_clients.at(id).endpoint);
        }
        return 0.0;
    }

    auto ServerHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                if (this->_suspiciousClients.count(this->_remoteEndpoint) && this->_suspiciousClients[this->_remoteEndpoint] >= MAX_GARBAGE_PACKETS) {
                    this->_startReceive();
                    return;
                }

                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    this->_handlePacket(packet);

                } catch (const std::exception &e) {
                    this->_suspiciousClients[this->_remoteEndpoint]++;
                    if (this->_suspiciousClients[this->_remoteEndpoint] == MAX_GARBAGE_PACKETS) {
                        engine::logger::Logger::warn("Server: Banning client " + this->_remoteEndpoint.getAddress() + ":" + std::to_string(this->_remoteEndpoint.getPort()) +
                                                     " for sending too many garbage packets");
                    } else if (this->_suspiciousClients[this->_remoteEndpoint] < MAX_GARBAGE_PACKETS) {
                        engine::logger::Logger::error("Server receive invalid packet: " + engine::logger::Logger::coloring(e.what(), MY_RED));
                    }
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
