/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Event
*/

#pragma once

#include "enums/EventOrigin.hpp"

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
            Event(enums::EventOrigin origin);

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
    };
}
