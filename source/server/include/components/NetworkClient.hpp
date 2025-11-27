/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkClient
*/

#pragma once

#include "network/Endpoint.hpp"

namespace components
{
    class NetworkClient
    {
        public:
            NetworkClient(const network::Endpoint &endpoint, uint32_t id);

            ~NetworkClient() = default;

            auto getEndpoint(void) const -> const network::Endpoint &;

            auto getId(void) const -> uint32_t;

            auto setEndpoint(const network::Endpoint &endpoint) -> void;

            auto setId(uint32_t id) -> void;

        private:
            network::Endpoint _endpoint;
            uint32_t          _id;
    };
}
