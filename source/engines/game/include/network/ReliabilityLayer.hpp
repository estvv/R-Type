/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ReliabilityLayer
*/

#pragma once

#include <chrono>
#include <map>
#include <mutex>
#include <vector>
#include "network/Endpoint.hpp"
#include "network/Packet.hpp"
#include "network/UDPSocket.hpp"

namespace game::network
{
    /**
     * @brief Opcode for batched resend packets
     */
    constexpr uint8_t BATCH_RESEND_OPCODE = 254;

    /**
     * @brief Maximum size of the batch buffer in bytes
     */
    constexpr std::size_t BATCH_MAX_SIZE = 1000;

    /**
     * @brief Size of the batch header (count field) in bytes
     */
    constexpr std::size_t BATCH_HEADER_SIZE = 2;

    /**
     * @brief Multiplier for RTT to calculate timeout
     */
    constexpr double RTT_MULTIPLIER = 1.5;

    /**
     * @brief Minimum timeout in milliseconds
     */
    constexpr double MIN_TIMEOUT_MS = 50.0;

    /**
     * @brief Initial RTT value
     */
    constexpr double INITIAL_RTT = 100.0;

    /**
     * @brief Information about a sent packet for retransmission
     */
    struct SentPacketInfo
    {
        public:
            Packet _packet;
            std::chrono::steady_clock::time_point _sendTime;
            uint32_t _sequenceId = 0;
            bool _reliable = false;
            int _resendCount = 0;
    };

    /**
     * @brief Reliability state for a specific peer
     */
    struct PeerState
    {
        public:
            uint32_t _localSequenceId = 0;
            uint32_t _remoteSequenceId = 0;
            uint32_t _ackBitfield = 0;
            double _rtt = INITIAL_RTT;
            std::vector<SentPacketInfo> _pendingPackets;
            bool _initialized = false;
    };

    /**
     * @brief Layer adding reliability to UDP communications
     */
    class ReliabilityLayer
    {
        public:
            explicit ReliabilityLayer(UDPSocket &socket);
            ~ReliabilityLayer() = default;

            /**
             * @brief Send a packet and handle retransmission if reliable
             */
            auto sendReliablePacket(Packet &packet, const Endpoint &endpoint, const std::function<void(const std::error_code &, std::size_t)> &callback) -> void;

            /**
             * @brief Process received packet, update ACKs/RTT and filter duplicates
             */
            auto onPacketReceived(const Packet &packet, const Endpoint &endpoint) -> bool;

            /**
             * @brief Update timeouts and resends
             */
            auto update(void) -> void;

            /**
             * @brief Remove a peer from the reliability tracking
             * @param endpoint The endpoint to remove
             */
            auto removePeer(const Endpoint &endpoint) -> void;

            /**
             * @brief Unpack a batched packet into individual packets
             * @param packet The batched packet
             * @return std::vector<Packet> List of unpacked packets
             */
            static auto unpackBatch(const Packet &packet) -> std::vector<Packet>;

            /**
             * @brief Get the RTT for a specific endpoint
             * @param endpoint The endpoint to get the RTT for
             * @return double The RTT in milliseconds
             */
            auto getRTT(const Endpoint &endpoint) -> double;

        private:
            /**
             * @brief Send a batch of packets to be resent
             */
            auto _sendBatchResend(const std::vector<std::reference_wrapper<Packet>> &packets, const Endpoint &endpoint, PeerState &state) -> void;

            /**
             * @brief Process ACKs from a received packet
             */
            auto _processAcks(PeerState &state, uint32_t ackId, uint32_t ackBitfield) -> void;

            /**
             * @brief Reference to the underlying UDP socket
             */
            UDPSocket *_socket;

            /**
             * @brief Map of peer states indexed by endpoint
             */
            std::map<Endpoint, PeerState> _peers;

            /**
             * @brief Mutex for thread safety
             */
            std::mutex _peersMutex;
    };
}
