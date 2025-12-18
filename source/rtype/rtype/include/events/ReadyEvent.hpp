/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ReadyEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class ReadyEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Ready Event object
             */
            ReadyEvent(enums::EventOrigin origin);

            /**
             * @brief Destroy the Ready Event object
             */
            ~ReadyEvent() = default;
    };

    /**
     * @brief Overload the output stream operator for ReadyEvent
     *
     * @param os The output stream
     * @param event The ReadyEvent to output
     * @return std::ostream& The output stream
     */
    auto operator<<(std::ostream &os, const ReadyEvent &) -> std::ostream &;
}
