/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Resolver
*/

#pragma once

#include <asio.hpp>

#include "network/Context.hpp"

namespace engine::network
{
    /**
     * @brief Class for resolving hostnames to IP addresses
     */
    class Resolver
    {
        public:
            /**
             * @brief Construct a new Resolver object
             *
             * @param context The network context
             */
            Resolver(Context &context);

            /**
             * @brief Destroy the Resolver object
             */
            ~Resolver() = default;

            /**
             * @brief Resolve a hostname and port to a list of endpoints
             *
             * @param protocol The protocol (e.g., asio::ip::udp)
             * @param host The hostname to resolve
             * @param port The port number as a string
             * @return A list of resolved endpoints
             */
            auto resolve(const asio::ip::udp &protocol, const std::string &host, const std::string &port) -> asio::ip::udp::resolver::results_type;

        private:
            /**
             * @brief The ASIO UDP resolver instance
             */
            asio::ip::udp::resolver _resolver;
    };
}
