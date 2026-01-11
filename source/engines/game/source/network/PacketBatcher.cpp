/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PacketBatcher
*/

#include "network/PacketBatcher.hpp"
#include <iostream>
#include "network/Packet.hpp"

namespace game::network
{
    PacketBatcher::PacketBatcher(ReliabilityLayer &reliabilityLayer) :
        _reliabilityLayer(&reliabilityLayer)
    {
    }

    auto PacketBatcher::add(const Packet &packet, const Endpoint &endpoint) -> void
    {
        bool reliable = packet.isReliable();
        Batch &batch = reliable ? this->_reliableBatches[endpoint] : this->_unreliableBatches[endpoint];

        std::vector<uint8_t> data = packet.serialize();

        // Check if adding this packet would exceed the max size
        if (!batch.empty && batch.buffer.size() + data.size() > _maxSize) {
            this->_flush(batch, endpoint, reliable);
        }

        if (batch.empty) {
            batch.firstPacketTime = std::chrono::steady_clock::now();
            batch.empty = false;
            // Reserve space for the count (uint16_t)
            uint16_t initialCount = 0;
            batch.buffer.push_back(static_cast<uint8_t>(initialCount & 0xFF));
            batch.buffer.push_back(static_cast<uint8_t>((initialCount >> 8) & 0xFF));
        }

        batch.buffer.insert(batch.buffer.end(), data.begin(), data.end());
        batch.count++;

        // Update the count at the beginning of the buffer
        batch.buffer[0] = static_cast<uint8_t>(batch.count & 0xFF);
        batch.buffer[1] = static_cast<uint8_t>((batch.count >> 8) & 0xFF);

        // If the batch is now full enough, flush it
        if (batch.buffer.size() >= _maxSize) {
            this->_flush(batch, endpoint, reliable);
        }
    }

    auto PacketBatcher::update(void) -> void
    {
        auto now = std::chrono::steady_clock::now();

        for (auto &[endpoint, batch] : this->_reliableBatches) {
            if (!batch.empty) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - batch.firstPacketTime);
                if (elapsed >= _maxDelay) {
                    this->_flush(batch, endpoint, true);
                }
            }
        }

        for (auto &[endpoint, batch] : this->_unreliableBatches) {
            if (!batch.empty) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - batch.firstPacketTime);
                if (elapsed >= _maxDelay) {
                    this->_flush(batch, endpoint, false);
                }
            }
        }
    }

    auto PacketBatcher::_flush(Batch &batch, const Endpoint &endpoint, bool reliable) -> void
    {
        if (batch.empty) {
            return;
        }

        // Create the Batch Packet
        Packet batchPacket(BATCH_PACKET_OPCODE, reliable);

        // Append the buffer (which already contains [Count][Packet1][Packet2]...)
        batchPacket.appendPayload(batch.buffer);

        // Send the batch packet
        this->_reliabilityLayer->sendReliablePacket(batchPacket, endpoint, [](const std::error_code &, std::size_t) -> void {
        });

        // Reset the batch
        batch.buffer.clear();
        batch.count = 0;
        batch.empty = true;
    }

    auto PacketBatcher::unpack(const Packet &batchPacket) -> std::vector<Packet>
    {
        std::vector<Packet> packets;
        const std::vector<uint8_t> &payload = batchPacket.getPayload();

        if (payload.size() < 2) {
            return packets;
        }

        uint16_t count = payload[0] | (static_cast<uint16_t>(payload[1]) << 8);
        std::size_t offset = 2;

        for (uint16_t i = 0; i < count; ++i) {
            if (offset >= payload.size()) {
                break;
            }

            // We need to find the size of the next packet.
            // Serialized packet: [Magic(4)][Opcode(1)][Seq(4)][Ack(4)][AckBitfield(4)][Reliable(1)][Size(2)]...
            // Size is at offset 18 (from start of packet).
            
            if (payload.size() - offset < 22) {
                // Not enough data for header
                break;
            }

            // Read size from the header within the payload
            // Header starts at `payload[offset]`
            // Size is at `payload[offset + 18]`
            
            uint16_t pSize = payload[offset + 18] | (static_cast<uint16_t>(payload[offset + 19]) << 8);
            std::size_t totalPacketSize = 22 + pSize;

            if (offset + totalPacketSize > payload.size()) {
                // Incomplete packet
                break;
            }

            // Extract packet data
            std::vector<uint8_t> packetData(payload.begin() + static_cast<std::ptrdiff_t>(offset), payload.begin() + static_cast<std::ptrdiff_t>(offset + totalPacketSize));
            
            try {
                Packet p = Packet::deserialize(packetData);
                packets.push_back(p);
            } catch (const std::exception &e) {
                std::cerr << "Failed to deserialize packet in batch: " << e.what() << '\n';
            }

            offset += totalPacketSize;
        }

        return packets;
    }
}
