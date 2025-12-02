/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkData
*/

#pragma once

#include "network/Endpoint.hpp"
#include "network/Packet.hpp"

namespace engine::network
{
    /**
     * @brief Class representing network data, encapsulating a Packet and an Endpoint
     */
    class NetworkData
    {
        public:
            /**
             * @brief Construct a new Network Data object
             *
             * @param packet The packet
             * @param endpoint The endpoint
             */
            NetworkData(const Packet &packet, const Endpoint &endpoint);

            /**
             * @brief Destroy the Network Data object
             */
            ~NetworkData() = default;

            /**
             * @brief Get the Packet object
             *
             * @return The Packet object
             */
            [[nodiscard]] auto getPacket(void) const -> const Packet &;

            /**
             * @brief Get the Endpoint object
             *
             * @return The Endpoint object
             */
            [[nodiscard]] auto getEndpoint(void) const -> const Endpoint &;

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
