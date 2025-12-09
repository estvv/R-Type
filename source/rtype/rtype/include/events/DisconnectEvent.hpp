/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectEvent
*/

#pragma once

#include "network/Endpoint.hpp"

namespace rtype::events
{
    class DisconnectEvent
    {
        public:
            /**
             * @brief Construct a new Disconnect Event object
             *
             * @param sender The endpoint of the sender
             */
            DisconnectEvent(const game::network::Endpoint &sender);

            /**
             * @brief Destroy the Disconnect Event object
             */
            ~DisconnectEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;
    };
}
