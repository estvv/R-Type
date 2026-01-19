/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkData
*/

#pragma once

#include "network/Endpoint.hpp"
#include "network/Packet.hpp"

namespace game::network
{
    /**
     * @brief Class representing network data, encapsulating a Packet and an Endpoint
     */
    class NetworkData
    {
        public:
            /**
             * @brief Construct a new Network Data object
             */
            NetworkData() = default;

            /**
             * @brief Construct a new Network Data object
             *
             * @param packet The packet
             * @param endpoint The endpoint
             */
            NetworkData(const Packet &packet, const Endpoint &endpoint);

            /**
             * @brief Construct a new Network Data object
             *
             * @param endpoint The endpoint
             * @param packet The packet
             */
            NetworkData(const Endpoint &endpoint, const Packet &packet);

            /**
             * @brief Destroy the Network Data object
             */
            ~NetworkData() = default;

            /**
             * @brief Get the Packet object
             *
             * @return The Packet object
             */
            auto getPacket(void) const -> const Packet &;

            /**
             * @brief Get the Packet object
             *
             * @return The Packet object
             */
            auto getPacket(void) -> Packet &;

            /**
             * @brief Get the Endpoint object
             *
             * @return The Endpoint object
             */
            auto getEndpoint(void) const -> const Endpoint &;

            /**
             * @brief Set the Packet object
             *
             * @param packet The Packet object
             */
            auto setPacket(const Packet &packet) -> void;

            /**
             * @brief Set the Endpoint object
             *
             * @param endpoint The Endpoint object
             */
            auto setEndpoint(const Endpoint &endpoint) -> void;

        private:
            /**
             * @brief The Packet object
             */
            Packet _packet;

            /**
             * @brief The Endpoint object
             */
            Endpoint _endpoint;
    };
}
