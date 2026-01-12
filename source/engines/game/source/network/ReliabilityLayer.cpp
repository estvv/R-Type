/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ReliabilityLayer
*/

#include "network/ReliabilityLayer.hpp"
#include <iostream>
#include "logger/Logger.hpp"

namespace game::network
{
    ReliabilityLayer::ReliabilityLayer(UDPSocket &socket) :
        _socket(&socket)
    {
    }

    auto ReliabilityLayer::sendReliablePacket(Packet &packet, const Endpoint &endpoint, const std::function<void(const std::error_code &, std::size_t)> &callback) -> void
    {
        std::scoped_lock lock(this->_peersMutex);
        PeerState &state = this->_peers[endpoint];

        state._localSequenceId++;
        packet.setSequenceId(state._localSequenceId);
        packet.setAckId(state._remoteSequenceId);
        packet.setAckBitfield(state._ackBitfield);

        if (packet.isReliable()) {
            SentPacketInfo info;
            info._packet = packet;
            info._sequenceId = state._localSequenceId;
            info._sendTime = std::chrono::steady_clock::now();
            info._reliable = true;
            info._resendCount = 0;
            state._pendingPackets.push_back(info);
        }

        this->_socket->asyncSendTo(packet, endpoint, callback);
    }

    auto ReliabilityLayer::onPacketReceived(const Packet &packet, const Endpoint &endpoint) -> bool
    {
        std::scoped_lock lock(this->_peersMutex);
        PeerState &state = this->_peers[endpoint];
        uint32_t seq = packet.getSequenceId();
        uint32_t ack = packet.getAckId();
        uint32_t bitfield = packet.getAckBitfield();

        this->_processAcks(state, ack, bitfield);

        if (packet.getOpcode() == BATCH_RESEND_OPCODE) {
            return true;
        }

        if (!state._initialized) {
            state._remoteSequenceId = seq;
            state._initialized = true;
            return true;
        }

        if (seq > state._remoteSequenceId) {
            uint32_t diff = seq - state._remoteSequenceId;

            if (diff < 32) {
                state._ackBitfield <<= diff;
                state._ackBitfield |= (1 << (diff - 1));
            } else {
                state._ackBitfield = 0;
                if (diff == 32) {
                    state._ackBitfield |= (1 << 31);
                }
            }
            state._remoteSequenceId = seq;
            return true;
        }

        if (seq == state._remoteSequenceId) {
            return false;
        }

        uint32_t diff = state._remoteSequenceId - seq;
        if (diff > 32) {
            return false;
        }

        if (state._ackBitfield & (1 << (diff - 1))) {
            return false;
        }

        state._ackBitfield |= (1 << (diff - 1));
        return true;
    }

    auto ReliabilityLayer::_processAcks(PeerState &state, uint32_t ackId, uint32_t ackBitfield) -> void
    {
        auto now = std::chrono::steady_clock::now();

        auto it = state._pendingPackets.begin();
        while (it != state._pendingPackets.end()) {
            bool acked = false;

            if (it->_sequenceId == ackId) {
                acked = true;
            } else if (it->_sequenceId < ackId) {
                uint32_t diff = ackId - it->_sequenceId;
                if (diff <= 32) {
                    if (ackBitfield & (1 << (diff - 1))) {
                        acked = true;
                    }
                }
            }

            if (acked) {
                if (it->_resendCount == 0) {
                    auto rttDuration = std::chrono::duration_cast<std::chrono::milliseconds>(now - it->_sendTime).count();
                    state._rtt = (state._rtt * 0.9) + (static_cast<double>(rttDuration) * 0.1);
                }
                it = state._pendingPackets.erase(it);
            } else {
                it++;
            }
        }
    }

    auto ReliabilityLayer::update(void) -> void
    {
        std::scoped_lock lock(this->_peersMutex);
        auto now = std::chrono::steady_clock::now();

        for (auto &[endpoint, state] : this->_peers) {
            std::vector<std::reference_wrapper<Packet>> resendQueue;

            for (auto &packetInfo : state._pendingPackets) {
                double timeoutMs = state._rtt * 1.5;
                if (timeoutMs < 50.0) {
                    timeoutMs = 50.0;
                }

                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - packetInfo._sendTime).count();

                if (static_cast<double>(elapsed) > timeoutMs) {
                    packetInfo._sendTime = now;
                    packetInfo._resendCount++;
                    resendQueue.push_back(std::ref(packetInfo._packet));
                }
            }

            if (!resendQueue.empty()) {
                this->_sendBatchResend(resendQueue, endpoint, state);
            }
        }
    }

    auto ReliabilityLayer::_sendBatchResend(const std::vector<std::reference_wrapper<Packet>> &packets, const Endpoint &endpoint, PeerState &state) -> void
    {
        Packet batch(BATCH_RESEND_OPCODE, false);
        batch.setSequenceId(0); // Ignored by receiver
        batch.setAckId(state._remoteSequenceId);
        batch.setAckBitfield(state._ackBitfield);

        std::vector<uint8_t> buffer;
        uint16_t count = 0;
        
        // Reserve space for count
        buffer.push_back(0);
        buffer.push_back(0);

        for (const auto &packetRef : packets) {
            std::vector<uint8_t> data = packetRef.get().serialize();
            
            if (buffer.size() + data.size() > 1000) {
                // Buffer full, send and start new
                // Write count
                buffer[0] = static_cast<uint8_t>(count & 0xFF);
                buffer[1] = static_cast<uint8_t>((count >> 8) & 0xFF);
                
                batch.appendPayload(buffer);
                this->_socket->asyncSendTo(batch, endpoint, [](const std::error_code &, std::size_t) -> void {});

                // Reset
                buffer.clear();
                count = 0;
                buffer.push_back(0);
                buffer.push_back(0);
                batch = Packet(BATCH_RESEND_OPCODE, false);
                batch.setSequenceId(0);
                batch.setAckId(state._remoteSequenceId);
                batch.setAckBitfield(state._ackBitfield);
            }
            
            buffer.insert(buffer.end(), data.begin(), data.end());
            count++;
        }

        if (count > 0) {
            buffer[0] = static_cast<uint8_t>(count & 0xFF);
            buffer[1] = static_cast<uint8_t>((count >> 8) & 0xFF);
            batch.appendPayload(buffer);
            this->_socket->asyncSendTo(batch, endpoint, [](const std::error_code &, std::size_t) -> void {});
        }
    }

    auto ReliabilityLayer::removePeer(const Endpoint &endpoint) -> void
    {
        std::scoped_lock lock(this->_peersMutex);
        this->_peers.erase(endpoint);
    }

    auto ReliabilityLayer::unpackBatch(const Packet &packet) -> std::vector<Packet>
    {
        std::vector<Packet> packets;
        const std::vector<uint8_t> &payload = packet.getPayload();

        if (payload.size() < 2) {
            return packets;
        }

        uint16_t count = payload[0] | (static_cast<uint16_t>(payload[1]) << 8);
        std::size_t offset = 2;

        for (uint16_t i = 0; i < count; ++i) {
            if (offset >= payload.size()) {
                break;
            }

            if (payload.size() - offset < 22) {
                break;
            }

            uint16_t pSize = payload[offset + 18] | (static_cast<uint16_t>(payload[offset + 19]) << 8);
            std::size_t totalPacketSize = 22 + pSize;

            if (offset + totalPacketSize > payload.size()) {
                break;
            }

            std::vector<uint8_t> packetData(payload.begin() + static_cast<std::ptrdiff_t>(offset), payload.begin() + static_cast<std::ptrdiff_t>(offset + totalPacketSize));
            
            try {
                Packet p = Packet::deserialize(packetData);
                packets.push_back(p);
            } catch (const std::exception &e) {
                engine::logger::Logger::debug("Failed to deserialize packet in resend batch: " + std::string(e.what()));
            }

            offset += totalPacketSize;
        }

        return packets;
    }
}
