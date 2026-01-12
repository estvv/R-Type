/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ReliabilityLayer
*/

#include "network/ReliabilityLayer.hpp"
#include <iostream>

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
            for (auto &packetInfo : state._pendingPackets) {
                double timeoutMs = state._rtt * 1.5;
                if (timeoutMs < 50.0) {
                    timeoutMs = 50.0;
                }

                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - packetInfo._sendTime).count();

                if (static_cast<double>(elapsed) > timeoutMs) {
                    packetInfo._sendTime = now;
                    packetInfo._resendCount++;

                    packetInfo._packet.setAckId(state._remoteSequenceId);
                    packetInfo._packet.setAckBitfield(state._ackBitfield);

                    this->_socket->asyncSendTo(packetInfo._packet, endpoint, [](const std::error_code &, std::size_t) -> void {
                    });
                }
            }
        }
    }

    auto ReliabilityLayer::removePeer(const Endpoint &endpoint) -> void
    {
        std::scoped_lock lock(this->_peersMutex);
        this->_peers.erase(endpoint);
    }
}
