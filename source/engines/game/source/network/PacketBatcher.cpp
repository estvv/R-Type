/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PacketBatcher
*/

#include "network/PacketBatcher.hpp"
#include <iostream>
#include "network/Packet.hpp"
#include "logger/Logger.hpp"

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

        if (!batch.empty && batch.buffer.size() + data.size() > BATCH_MAX_SIZE) {
            this->_flush(batch, endpoint, reliable);
        }

        if (batch.empty) {
            batch.firstPacketTime = std::chrono::steady_clock::now();
            batch.empty = false;
            
            batch.buffer.push_back(0);
            batch.buffer.push_back(0);
        }

        batch.buffer.insert(batch.buffer.end(), data.begin(), data.end());
        batch.count++;

        batch.buffer[0] = static_cast<uint8_t>(batch.count & 0xFF);
        batch.buffer[1] = static_cast<uint8_t>((batch.count >> 8) & 0xFF);

        if (batch.buffer.size() >= BATCH_MAX_SIZE) {
            this->_flush(batch, endpoint, reliable);
        }
    }

    auto PacketBatcher::update(void) -> void
    {
        auto now = std::chrono::steady_clock::now();

        for (auto &[endpoint, batch] : this->_reliableBatches) {
            if (!batch.empty) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - batch.firstPacketTime);
                if (elapsed.count() >= BATCH_MAX_DELAY_MS) {
                    this->_flush(batch, endpoint, true);
                }
            }
        }

        for (auto &[endpoint, batch] : this->_unreliableBatches) {
            if (!batch.empty) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - batch.firstPacketTime);
                if (elapsed.count() >= BATCH_MAX_DELAY_MS) {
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

        if (payload.size() < BATCH_HEADER_SIZE) {
            return packets;
        }

        uint16_t count = payload[0] | (static_cast<uint16_t>(payload[1]) << 8);
        std::size_t offset = BATCH_HEADER_SIZE;

        for (uint16_t i = 0; i < count; ++i) {
            if (offset >= payload.size()) {
                break;
            }

            if (payload.size() - offset < PACKET_HEADER_SIZE) {
                break;
            }

            uint16_t pSize = payload[offset + PACKET_PAYLOAD_SIZE_OFFSET] | (static_cast<uint16_t>(payload[offset + PACKET_PAYLOAD_SIZE_OFFSET + 1]) << 8);
            std::size_t totalPacketSize = PACKET_HEADER_SIZE + pSize;

            if (offset + totalPacketSize > payload.size()) {
                break;
            }

            std::vector<uint8_t> packetData(payload.begin() + static_cast<std::ptrdiff_t>(offset), payload.begin() + static_cast<std::ptrdiff_t>(offset + totalPacketSize));
            
            try {
                Packet p = Packet::deserialize(packetData);
                packets.push_back(p);
            } catch (const std::exception &e) {
                engine::logger::Logger::debug("Failed to deserialize packet in batch: " + std::string(e.what()));
            }

            offset += totalPacketSize;
        }

        return packets;
    }
}
