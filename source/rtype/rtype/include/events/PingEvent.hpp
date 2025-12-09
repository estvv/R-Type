/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#pragma once

#include <string>
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class PingEvent
    {
        public:
            /**
             * @brief Construct a new Ping Event object
             *
             * @param sender The endpoint of the sender
             * @param message The string object
             */
            PingEvent(const game::network::Endpoint &sender, const std::string &message);

            /**
             * @brief Destroy the Ping Event object
             */
            ~PingEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Get the Data object
             *
             * @return The string object
             */
            auto getMessage(void) const -> std::string;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

            /**
             * @brief Set the Data object
             *
             * @param data The string object
             */
            auto setMessage(const std::string &message) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The string object
             */
            std::string _message;
    };
}
