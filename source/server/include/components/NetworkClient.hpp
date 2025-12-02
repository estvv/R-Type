/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkClient
*/

#pragma once

#include "network/Endpoint.hpp"

namespace server::components
{
    /**
     * @brief Class representing a network client
     */
    class NetworkClient
    {
        public:
            /**
             * @brief Construct a new Network Client object
             *
             * @param endpoint The network endpoint
             * @param id The client ID
             */
            NetworkClient(const engine::network::Endpoint &endpoint, uint32_t id);

            /**
             * @brief Destroy the Network Client object
             */
            ~NetworkClient() = default;

            /**
             * @brief Get the Endpoint object
             *
             * @return The Endpoint object
             */
            [[nodiscard]] auto getEndpoint(void) const -> const engine::network::Endpoint &;

            /**
             * @brief Get the Id object
             *
             * @return The client ID
             */
            [[nodiscard]] auto getId(void) const -> uint32_t;

            /**
             * @brief Set the Endpoint object
             *
             * @param endpoint The Endpoint object
             */
            auto setEndpoint(const engine::network::Endpoint &endpoint) -> void;

            /**
             * @brief Set the Id object
             *
             * @param id The client ID
             */
            auto setId(uint32_t id) -> void;

        private:
            engine::network::Endpoint _endpoint;
            uint32_t                  _id;
    };
}
