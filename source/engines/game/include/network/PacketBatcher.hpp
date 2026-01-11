/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PacketBatcher
*/

#pragma once

#include <chrono>
#include <map>
#include <vector>
#include "network/Packet.hpp"
#include "network/ReliabilityLayer.hpp"
#include "network/Endpoint.hpp"

namespace game::network
{
    /**
     * @brief Opcode for batched packets
     */
    constexpr uint8_t BATCH_PACKET_OPCODE = 255;

    /**
     * @brief Class handling packet aggregation (batching) to optimize throughput
     */
    class PacketBatcher
    {
        public:
            /**
             * @brief Construct a new Packet Batcher object
             *
             * @param reliabilityLayer Reference to the reliability layer to send packets through
             */
            explicit PacketBatcher(ReliabilityLayer &reliabilityLayer);

            ~PacketBatcher() = default;

            /**
             * @brief Add a packet to the batch for a specific endpoint
             *
             * @param packet The packet to add
             * @param endpoint The target endpoint
             */
            auto add(const Packet &packet, const Endpoint &endpoint) -> void;

            /**
             * @brief Update the batcher, flushing packets that exceeded the time limit
             */
            auto update(void) -> void;

            /**
             * @brief Unpack a batched packet into individual packets
             *
             * @param batchPacket The received batched packet
             * @return std::vector<Packet> The list of individual packets
             */
            static auto unpack(const Packet &batchPacket) -> std::vector<Packet>;

        private:
            /**
             * @brief Structure representing a batch of packets
             */
            struct Batch {
                std::vector<uint8_t> buffer;
                uint16_t count = 0;
                std::chrono::steady_clock::time_point firstPacketTime;
                bool empty = true;
            };

            /**
             * @brief Flush a specific batch
             *
             * @param batch The batch to flush
             * @param endpoint The target endpoint
             * @param reliable Whether the batch is reliable
             */
            auto _flush(Batch &batch, const Endpoint &endpoint, bool reliable) -> void;

            /**
             * @brief Reference to the reliability layer
             */
            ReliabilityLayer *_reliabilityLayer;

            /**
             * @brief Maximum size of a batch payload in bytes
             */
            static constexpr std::size_t _maxSize = 1000;

            /**
             * @brief Maximum delay for a batch in milliseconds
             */
            static constexpr std::chrono::milliseconds _maxDelay{10};

            /**
             * @brief Batches for reliable packets, indexed by endpoint
             */
            std::map<Endpoint, Batch> _reliableBatches;

            /**
             * @brief Batches for unreliable packets, indexed by endpoint
             */
            std::map<Endpoint, Batch> _unreliableBatches;
    };
}
