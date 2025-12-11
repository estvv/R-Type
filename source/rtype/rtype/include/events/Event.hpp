/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Event
*/

#pragma once

#include "events/EventOrigin.hpp"

namespace rtype::events
{
    class Event
    {
        public:
            /**
             * @brief Construct a new Event object
             *
             * @param origin The origin of the event
             */
            Event(EventOrigin origin);

            /**
             * @brief Destroy the Event object
             */
            ~Event() = default;

            /**
             * @brief Get the origin of the event
             *
             * @return EventOrigin
             */
            auto getOrigin(void) const -> EventOrigin;

            /**
             * @brief Set the origin of the event
             *
             * @param origin EventOrigin
             */
            auto setOrigin(EventOrigin origin) -> void = delete;

        protected:
            /**
             * @brief The origin of the event
             */
            EventOrigin _origin;
    };
}
