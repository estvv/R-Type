/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Endpoint
*/

#pragma once

#include <asio.hpp>
#include <string>

namespace network
{
    class Endpoint
    {
        public:
            /**
             * @brief Construct a new Endpoint object
             */
            Endpoint(void) = default;

            /**
             * @brief Construct a new Endpoint object
             *
             * @param udp The asio UDP endpoint
             * @param port The port number
             */
            Endpoint(asio::ip::udp udp, unsigned short port);

            /**
             * @brief Construct a new Endpoint object
             *
             * @param endpoint The asio UDP endpoint
             */
            Endpoint(const asio::ip::udp::endpoint &endpoint);

            Endpoint(asio::ip::basic_resolver_entry<asio::ip::udp> resolverEntry);

            /**
             * @brief Destroy the Endpoint object
             */
            ~Endpoint() = default;

            auto operator<(const Endpoint &other) const -> bool;
            auto operator==(const Endpoint &other) const -> bool;

            /**
             * @brief Get the Address object
             *
             * @return the IP address as a string
             */
            [[nodiscard]] auto getAddress(void) const -> std::string;

            /**
             * @brief Get the Port object
             *
             * @return the port number
             */
            [[nodiscard]] auto getPort(void) const -> unsigned short;

            /**
             * @brief Get the Instance object
             *
             * @return the asio object instance
             */
            auto getInstance(void) -> asio::ip::udp::endpoint &;

            /**
             * @brief Get the Instance object
             *
             * @return the asio object instance
             */
            auto getInstance(void) const -> const asio::ip::udp::endpoint &;

        private:
            /**
             * @brief The asio object instance
             */
            asio::ip::udp::endpoint _endpoint;
    };
}
