/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client
*/

#include "network/handlers/ClientHandler.hpp"

namespace game::network::handlers
{
    ClientHandler::ClientHandler(const std::string &host, const std::string &port) :
        ANetworkHandler(host, port), _resendTimer(this->_ioContext.getInstance())
    {
        Resolver resolver(_ioContext);

        this->_serverEndpoint = *resolver.resolve(asio::ip::udp::v4(), host, port).begin();

        this->_socket.bind(0);

        this->_startReceive();
        this->_resendPackets();
        this->_ioThread.start([this]() -> void {
            this->_ioContext.run();
        });
    }

    ClientHandler::~ClientHandler()
    {
        try {
            this->_resendTimer.cancel();
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Error canceling timer in ClientHandler destructor: " + std::string(e.what()));
        }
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
        Packet p = packet;
        p.setSequenceId(this->_currentSequenceId);
        p.setAckId(this->_lastReceivedSequenceId);
        p.setAckBitfield(this->_receivedBitfield);
        this->_currentSequenceId++;

        if (p.isReliable()) {
            this->_pendingPackets.push_back({p, std::chrono::steady_clock::now()});
        }

        this->_socket.asyncSendTo(p, this->_serverEndpoint, [onSent](const std::error_code &error, std::size_t /*bytes_transferred*/) -> void {
            if (error) {
                engine::logger::Logger::error("Client send error: " + engine::logger::Logger::coloring(error.message(), MY_RED));
            }
            if (onSent) {
                onSent();
            }
        });
    }

    auto ClientHandler::sendTo(const NetworkData &data, const std::function<void()> &onSent) -> void
    {
        this->sendTo(data.getPacket(), data.getEndpoint(), onSent);
    }

    auto ClientHandler::_processAck(const Packet &packet) -> void
    {
        uint32_t ack = packet.getAckId();
        uint32_t ackBitfield = packet.getAckBitfield();

        for (auto it = this->_pendingPackets.begin(); it != this->_pendingPackets.end();) {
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
                it = this->_pendingPackets.erase(it);
            } else {
                it++;
            }
        }
    }

    auto ClientHandler::_handleSequence(const Packet &packet) -> bool
    {
        uint32_t seq = packet.getSequenceId();

        if (seq > this->_lastReceivedSequenceId) {
            uint32_t diff = seq - this->_lastReceivedSequenceId;
            if (diff > 32) {
                this->_receivedBitfield = 0;
            } else {
                this->_receivedBitfield <<= diff;
                this->_receivedBitfield |= (1 << (diff - 1));
            }
            this->_lastReceivedSequenceId = seq;
            return true;
        }
        if (seq < this->_lastReceivedSequenceId) {
            uint32_t diff = this->_lastReceivedSequenceId - seq;
            if (diff <= 32) {
                if (this->_receivedBitfield & (1 << (diff - 1))) {
                    return false; // Duplicate
                }
                this->_receivedBitfield |= (1 << (diff - 1));
                return true;
            }
            return false; // Too old
        }
        return false; // Duplicate
    }

    auto ClientHandler::_startReceive(void) -> void
    {
        this->_socket.asyncReceiveFrom(asio::buffer(this->_recvBuffer), this->_senderEndpoint, [this](const std::error_code &error, std::size_t bytes_transferred) -> void {
            if (!error) {
                try {
                    std::vector<uint8_t> data(bytes_transferred);
                    std::copy_n(this->_recvBuffer.begin(), bytes_transferred, data.begin());
                    Packet packet = Packet::deserialize(data);

                    this->_processAck(packet);

                    if (this->_handleSequence(packet)) {
                        std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
                        this->_incomingPackets.emplace_back(packet, this->_senderEndpoint);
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

    auto ClientHandler::_resendPackets(void) -> void
    {
        this->_resendTimer.expires_after(asio::chrono::milliseconds(PACKET_RETRY_TIMEOUT_MS / 2));
        this->_resendTimer.async_wait([this](const std::error_code &error) -> void {
            if (!error) {
                auto now = std::chrono::steady_clock::now();
                for (auto &pending : this->_pendingPackets) {
                    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - pending.lastSentTime).count() > static_cast<int64_t>(PACKET_RETRY_TIMEOUT_MS)) {
                        engine::logger::Logger::warn("Client Resending packet " + std::to_string(pending.packet.getSequenceId()));
                        this->_socket.asyncSendTo(pending.packet, this->_serverEndpoint, [](const std::error_code &, std::size_t) -> void {
                        });
                        pending.lastSentTime = now;
                    }
                }
                this->_resendPackets();
            }
        });
    }
}
