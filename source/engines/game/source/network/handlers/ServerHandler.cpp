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
        ANetworkHandler(port), _resendTimer(this->_ioContext.getInstance())
    {
        this->_startReceive();
        this->_resendPackets();
        this->_ioThread.start([this]() -> void {
            this->_ioContext.run();
        });
    }

    ServerHandler::~ServerHandler()
    {
        try {
            this->_resendTimer.cancel();
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Error canceling timer in ServerHandler destructor: " + std::string(e.what()));
        }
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

                if (p.isReliable()) {
                    client.second.pendingPackets.push_back({p, std::chrono::steady_clock::now()});
                }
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
        this->_clients[id] = {.endpoint = endpoint, .username = username, .currentSequenceId = 0, .lastReceivedSequenceId = 0, .receivedBitfield = 0, .pendingPackets = {}};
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

    auto ServerHandler::_processAck(Client &client, const Packet &packet) -> void
    {
        uint32_t ack = packet.getAckId();
        uint32_t ackBitfield = packet.getAckBitfield();

        for (auto it = client.pendingPackets.begin(); it != client.pendingPackets.end();) {
            bool acked = false;
            uint32_t seq = it->packet.getSequenceId();

            if (seq == ack) {
                acked = true;
            } else if (seq < ack) {
                uint32_t diff = ack - seq;
                if (diff <= 32 && (ackBitfield & (1 << (diff - 1)))) {
                    acked = true;
                }
            }

            if (acked) {
                it = client.pendingPackets.erase(it);
            } else {
                ++it;
            }
        }
    }

    auto ServerHandler::_handleSequence(Client &client, const Packet &packet) -> bool
    {
        uint32_t seq = packet.getSequenceId();

        if (seq > client.lastReceivedSequenceId) {
            uint32_t diff = seq - client.lastReceivedSequenceId;
            if (diff > 32) {
                client.receivedBitfield = 0;
            } else {
                client.receivedBitfield <<= diff;
                client.receivedBitfield |= (1 << (diff - 1));
            }
            client.lastReceivedSequenceId = seq;
            return true;
        }
        if (seq < client.lastReceivedSequenceId) {
            uint32_t diff = client.lastReceivedSequenceId - seq;
            if (diff <= 32) {
                if (client.receivedBitfield & (1 << (diff - 1))) {
                    return false; // Duplicate
                }
                client.receivedBitfield |= (1 << (diff - 1));
                return true;
            }
            return false; // Too old
        }
        return false; // Duplicate (seq == last)
    }

    auto ServerHandler::_handlePacket(const Packet &packet) -> void
    {
        engine::logger::Logger::debug("Server received packet from " + this->_remoteEndpoint.getAddress() + ":" + std::to_string(this->_remoteEndpoint.getPort()) +
                                      " [Seq: " + std::to_string(packet.getSequenceId()) + ", Ack: " + std::to_string(packet.getAckId()) + "]");

        bool isDuplicate = false;
        for (auto &client : this->_clients) {
            if (client.second.endpoint == this->_remoteEndpoint) {
                this->_processAck(client.second, packet);
                if (!this->_handleSequence(client.second, packet)) {
                    isDuplicate = true;
                }
                break;
            }
        }

        if (!isDuplicate) {
            std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
            this->_incomingPackets.emplace_back(packet, this->_remoteEndpoint);
        } else {
            engine::logger::Logger::debug("Server ignored duplicate packet");
        }
    }

    auto ServerHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_remoteEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    this->_handlePacket(packet);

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

    auto ServerHandler::_resendPackets(void) -> void
    {
        this->_resendTimer.expires_after(asio::chrono::milliseconds(PACKET_RETRY_TIMEOUT_MS / 2));
        this->_resendTimer.async_wait([this](const std::error_code &error) -> void {
            if (!error) {
                auto now = std::chrono::steady_clock::now();
                for (auto &client : this->_clients) {
                    for (auto &pending : client.second.pendingPackets) {
                        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - pending.lastSentTime).count() > static_cast<int64_t>(PACKET_RETRY_TIMEOUT_MS)) {
                            engine::logger::Logger::warn("Server Resending packet " + std::to_string(pending.packet.getSequenceId()) + " to " + client.second.username);
                            this->_socket.asyncSendTo(pending.packet, client.second.endpoint, [](const std::error_code &, std::size_t) -> void {
                            });
                            pending.lastSentTime = now;
                        }
                    }
                }
                this->_resendPackets();
            }
        });
    }
}
