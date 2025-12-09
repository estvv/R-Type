/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#pragma once

#include <string>
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class AckConnectEvent
    {
        public:
            /**
             * @brief Construct a new Ping Event object
             *
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            AckConnectEvent(const game::network::Endpoint &sender);

            /**
             * @brief Destroy the Ping Event object
             */
            ~AckConnectEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;
    };
}
