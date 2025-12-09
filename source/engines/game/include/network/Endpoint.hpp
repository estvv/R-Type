/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Endpoint
*/

#pragma once

#include <asio.hpp>
#include <string>

namespace game::network
{
    /**
     * @brief Class representing a network endpoint
     */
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

            /**
             * @brief Construct a new Endpoint object
             *
             * @param resolverEntry The resolver entry
             */
            Endpoint(const asio::ip::basic_resolver_entry<asio::ip::udp> &resolverEntry);

            /**
             * @brief Construct a new Endpoint object
             */
            Endpoint(const Endpoint &) = default;

            /**
             * @brief Move construct a new Endpoint object
             */
            Endpoint(Endpoint &&) = default;

            /**
             * @brief Destroy the Endpoint object
             */
            ~Endpoint() = default;

            /**
             * @brief Assign an Endpoint object
             */
            auto operator=(const Endpoint &) -> Endpoint & = default;

            /**
             * @brief Move assign an Endpoint object
             */
            auto operator=(Endpoint &&) -> Endpoint & = default;

            /**
             * @brief Compare two Endpoint objects
             *
             * @param other The other Endpoint object
             * @return true if this Endpoint is less than the other
             * @return false otherwise
             */
            auto operator<(const Endpoint &other) const -> bool;

            /**
             * @brief Compare two Endpoint objects for equality
             *
             * @param other The other Endpoint object
             * @return true if both Endpoints are equal
             * @return false otherwise
             */
            auto operator==(const Endpoint &other) const -> bool;

            /**
             * @brief Get the Address object
             *
             * @return the IP address as a string
             */
            auto getAddress(void) const -> std::string;

            /**
             * @brief Get the Port object
             *
             * @return the port number
             */
            auto getPort(void) const -> unsigned short;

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

    /**
     * @brief Output stream operator for Endpoint
     *
     * @param os The output stream
     * @param endpoint The endpoint to output
     * @return the output stream
     */
    auto operator<<(std::ostream &os, const Endpoint &endpoint) -> std::ostream &;
}
