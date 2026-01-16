/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Event
*/

#pragma once

#include "enums/EventOrigin.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class Event
    {
        public:
            /**
             * @brief Construct a new Event object
             *
             * @param origin The origin of the event
             * @param issuer The network endpoint of the issuer (optional)
             */
            Event(enums::EventOrigin origin, const game::network::Endpoint &issuer = game::network::Endpoint());

            /**
             * @brief Destroy the Event object
             */
            ~Event() = default;

            /**
             * @brief Get the origin of the event
             *
             * @return EventOrigin
             */
            auto getOrigin(void) const -> enums::EventOrigin;

            /**
             * @brief Get the issuer endpoint of the event
             *
             * @return The network endpoint of the issuer
             */
            auto getIssuer(void) const -> const game::network::Endpoint &;

            /**
             * @brief Set the origin of the event
             *
             * @param origin EventOrigin
             */
            auto setOrigin(enums::EventOrigin origin) -> void = delete;

        protected:
            /**
             * @brief The origin of the event
             */
            enums::EventOrigin _origin;

            /**
             * @brief The network endpoint of the issuer
             */
            game::network::Endpoint _issuer;
    };
}
