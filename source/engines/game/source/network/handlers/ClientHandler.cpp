/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Client
*/

#include "network/handlers/ClientHandler.hpp"

namespace game::network::handlers
{
    ClientHandler::ClientHandler(const std::string &host, const std::string &port) :
        ANetworkHandler(host, port), _lastPacketSentTime(std::chrono::steady_clock::now())
    {
        Resolver resolver(_ioContext);

        this->_serverEndpoint = *resolver.resolve(asio::ip::udp::v4(), host, port).begin();

        this->_socket.bind(0);

        this->_startReceive();
        this->_ioThread.start([this]() -> void {
            this->_ioContext.run();
        });
    }

    ClientHandler::~ClientHandler()
    {
        this->_socket.close();
        this->_ioContext.stop();
        this->_ioThread.stop();
    }

    auto ClientHandler::getServerEndpoint(void) const -> const Endpoint &
    {
        return this->_serverEndpoint;
    }

    auto ClientHandler::getClientEndpoint(void) const -> const Endpoint &
    {
        return this->_senderEndpoint;
    }

    auto ClientHandler::sendTo(const Packet &packet, const Endpoint &, const std::function<void()> &onSent) -> void
    {
        this->_lastPacketSentTime = std::chrono::steady_clock::now();
        Packet p = packet;
        this->_reliabilityLayer.sendReliablePacket(p, this->_serverEndpoint, [onSent](const std::error_code &error, std::size_t) -> void {
            if (error) {
                engine::logger::Logger::error("Client send error: " + engine::logger::Logger::coloring(error.message(), MY_RED));
            }
            if (onSent) {
                onSent();
            }
        });
    }

    auto ClientHandler::sendTo(const Packet &packet, const Endpoint &) -> void
    {
        this->sendTo(packet, Endpoint(), nullptr);
    }

    auto ClientHandler::sendTo(const NetworkData &data, const std::function<void()> &onSent) -> void
    {
        this->sendTo(data.getPacket(), data.getEndpoint(), onSent);
    }

    auto ClientHandler::getLastPacketSentTime(void) const -> std::chrono::steady_clock::time_point
    {
        return this->_lastPacketSentTime;
    }

    auto ClientHandler::resetConnection(void) -> void
    {
        this->_reliabilityLayer.removePeer(this->_serverEndpoint);
        std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
        this->_incomingPackets.clear();
    }

    auto ClientHandler::getRTT(void) -> double
    {
        return this->_reliabilityLayer.getRTT(this->_serverEndpoint);
    }

    auto ClientHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_senderEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    if (this->_reliabilityLayer.onPacketReceived(packet, this->_senderEndpoint)) {
                        if (packet.getOpcode() == game::network::BATCH_RESEND_OPCODE) {
                            auto packets = ReliabilityLayer::unpackBatch(packet);
                            for (auto &p : packets) {
                                if (this->_reliabilityLayer.onPacketReceived(p, this->_senderEndpoint)) {
                                    std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
                                    this->_incomingPackets.emplace_back(p, this->_senderEndpoint);
                                }
                            }
                        } else {
                            std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
                            this->_incomingPackets.emplace_back(packet, this->_senderEndpoint);
                        }
                    } else {
                        engine::logger::Logger::debug("Client ignored duplicate packet");
                    }

                } catch (const std::exception &e) {
                    engine::logger::Logger::error("Client receive invalid packet: " + engine::logger::Logger::coloring(e.what(), MY_RED));
                }
            } else {
                if (error != asio::error::operation_aborted && error != asio::error::connection_reset) {
                    engine::logger::Logger::warn("Client receive error: " + error.message());
                }
            }

            if (error != asio::error::operation_aborted) {
                this->_startReceive();
            }
        });
    }
}
